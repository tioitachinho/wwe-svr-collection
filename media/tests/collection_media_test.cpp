#include "collection_media.h"

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <random>
#include <string_view>
#include <vector>

namespace fs = std::filesystem;
using Bytes = std::vector<std::uint8_t>;

void Check(bool success, const char* message) {
    if (!success) {
        std::cerr << message << '\n';
        std::exit(1);
    }
}

void Write32(Bytes& bytes, std::size_t offset, std::uint32_t value, bool big_endian) {
    for (unsigned byte = 0; byte < 4; ++byte) {
        const auto shift = 8 * (big_endian ? 3 - byte : byte);
        bytes[offset + byte] = static_cast<std::uint8_t>(value >> shift);
    }
}

void WriteString(Bytes& bytes, std::size_t offset, std::string_view value) {
    std::copy(value.begin(), value.end(), bytes.begin() + offset);
}

Bytes SyntheticXex(std::uint32_t title, std::uint32_t media, std::size_t size = 4096) {
    Bytes xex(size);
    WriteString(xex, 0, "XEX2");
    Write32(xex, 8, 0x1000, true);
    Write32(xex, 0x14, 1, true);
    Write32(xex, 0x18, 0x00040006, true);
    Write32(xex, 0x1c, 0x100, true);
    Write32(xex, 0x100, media, true);
    Write32(xex, 0x10c, title, true);
    xex[0x112] = xex[0x113] = 1;
    return xex;
}

Bytes SyntheticDisc(const Bytes& xex) {
    constexpr std::size_t sector = 2048;
    constexpr std::size_t descriptor = 32 * sector;
    constexpr std::size_t root = 33 * sector;
    constexpr std::size_t xex_offset = 34 * sector;
    Bytes image(xex_offset + xex.size());
    WriteString(image, descriptor, "MICROSOFT*XBOX*MEDIA");
    WriteString(image, descriptor + 0x7ec, "MICROSOFT*XBOX*MEDIA");
    Write32(image, descriptor + 20, 33, false);
    Write32(image, descriptor + 24, sector, false);
    Write32(image, root + 4, 34, false);
    Write32(image, root + 8, static_cast<std::uint32_t>(xex.size()), false);
    image[root + 13] = 11;
    WriteString(image, root + 14, "default.xex");
    std::copy(xex.begin(), xex.end(), image.begin() + xex_offset);
    return image;
}

void WriteBytes(const fs::path& file, const Bytes& image) {
    std::ofstream output(file, std::ios::binary);
    Check(static_cast<bool>(output.write(reinterpret_cast<const char*>(image.data()), image.size())),
        "Could not write synthetic XDVDFS fixture");
}

void WriteIso(const fs::path& file, const Bytes& xex) {
    WriteBytes(file, SyntheticDisc(xex));
}

void WriteSvod(const fs::path& file, const Bytes& xex) {
    Bytes header(0x1800);
    WriteString(header, 0, "LIVE");
    Write32(header, 0x344, 0x7000, true);
    Write32(header, 0x3a9, 1, true);
    WriteBytes(file, header);
    auto data = file;
    data += ".data";
    Check(fs::create_directory(data), "Create synthetic SVOD data folder");
    auto disc = SyntheticDisc(xex);
    disc.insert(disc.begin(), 0x2000, 0);
    WriteBytes(data / "Data0000", disc);
}

int main() {
    using collection_media::ExtractIso;
    using collection_media::Inspect;
    const auto root = fs::canonical(fs::current_path());
    const auto fixtures = root / ("collection-media-fixtures-" + std::to_string(std::random_device{}()));
    Check(fs::create_directory(fixtures), "Could not create fixture directory");
    const auto iso = fixtures / "input.iso";
    const auto output = fixtures / "installed";
    std::string error;

    WriteIso(iso, SyntheticXex(0x5451080B, 0x5E35F037));
    auto inspection = Inspect(iso);
    Check(inspection && inspection.year == 2008, "2008 identity");
    Check(!Inspect(iso, 2009), "Wrong expected year");
    Check(ExtractIso(iso, output, 2008, error), "Extract valid 2008 fixture");
    Check(static_cast<bool>(Inspect(output, 2008)), "Inspect extracted 2008 fixture");
    Check(!ExtractIso(iso, output, 2008, error), "Reject existing destination");
    const auto god = fixtures / "svod";
    WriteSvod(god, SyntheticXex(0x5451080B, 0x5E35F037));
    const auto svod = Inspect(fixtures / "svod.data" / "Data0000", 2008);
    Check(svod && svod.games_on_demand, "Identify synthetic Games on Demand data file");
    Check(!Inspect(god, 2009), "Reject Games on Demand wrong title");
    const auto god_output = fixtures / "from-svod";
    Check(ExtractIso(god, god_output, 2008, error), "Extract synthetic Games on Demand copy");
    Check(static_cast<bool>(Inspect(god_output, 2008)), "Verify extracted Games on Demand data");

    WriteIso(iso, SyntheticXex(0x54510826, 0x7AFA4596));
    Check(static_cast<bool>(Inspect(iso, 2009)), "2009 identity");
    WriteIso(iso, SyntheticXex(0x54510844, 0x518DE415));
    Check(static_cast<bool>(Inspect(iso, 2010)), "2010 identity");
    WriteIso(iso, SyntheticXex(0x54510844, 0x00000001));
    Check(!Inspect(iso, 2010), "Wrong media ID");
    Check(!ExtractIso(iso, fixtures / "rejected", 2010, error), "Refuse extraction of wrong media");
    Check(!fs::exists(fixtures / "rejected"), "Rejected media publishes no destination");

    WriteIso(iso, SyntheticXex(0x5451085D, 0x12345678));
    Check(!Inspect(iso, 2011), "Reject wrong 2011 XEX size");
    auto xex = SyntheticXex(0x5451085D, 0x12345678, 15020032);
    // Synthetic checksum fixture bytes calculated with Python zlib, with no original game data.
    Write32(xex, xex.size() - 4, 0x205F2D16, true);
    WriteIso(iso, xex);
    Check(static_cast<bool>(Inspect(iso, 2011)), "Accept matching 2011 CRC");
    const auto install2011 = fixtures / "installed-2011";
    Check(ExtractIso(iso, install2011, 2011, error), "Extract valid 2011 fixture");
    Check(static_cast<bool>(Inspect(install2011, 2011)), "Verify extracted 2011 CRC");
    xex.back() ^= 1;
    WriteIso(iso, xex);
    Check(!Inspect(iso, 2011), "Reject damaged 2011 CRC");

    const auto resolved_fixtures = fs::canonical(fixtures);
    const bool own_fixtures = resolved_fixtures == fixtures && resolved_fixtures.parent_path() == root;
    Check(own_fixtures && fs::remove_all(resolved_fixtures) > 0, "Clean fixture directory");
}
