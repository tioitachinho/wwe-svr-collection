#include "collection_media.h"
#include "vendor/x360fs.h"

#include <algorithm>
#include <array>
#include <fstream>
#include <iterator>
#include <random>
#include <system_error>
#include <vector>

namespace collection_media {
namespace {

namespace fs = std::filesystem;

struct Revision {
    int year;
    std::uint32_t title_id;
    std::uint32_t media_id;
};

// 2007–2010 README requirements and the 2011 launcher verifier in the audited clones.
constexpr Revision revisions[] = {
    {2007, 0x545107E0, 0x31981C72},
    {2008, 0x5451080B, 0x5E35F037},
    {2009, 0x54510826, 0x7AFA4596},
    {2010, 0x54510844, 0x518DE415},
    {2011, 0x5451085D, 0},
};
constexpr std::size_t xex_2011_size = 15020032;
constexpr std::uint32_t xex_2011_crc32 = 0xD2719517;

constexpr auto MakeCrcTable() {
    std::array<std::uint32_t, 256> table{};
    for (std::uint32_t index = 0; index < table.size(); ++index) {
        std::uint32_t value = index;
        for (int bit = 0; bit < 8; ++bit) {
            value = (value >> 1) ^ ((value & 1) ? 0xEDB88320u : 0);
        }
        table[index] = value;
    }
    return table;
}

bool Matches2011(const fs::path& source, bool directory, bool god) {
    std::vector<std::uint8_t> bytes;
    if (directory) {
        const fs::path xex = source / "default.xex";
        std::error_code ec;
        if (fs::file_size(xex, ec) != xex_2011_size) {
            return false;
        }
        bytes.resize(xex_2011_size);
        std::ifstream input(xex, std::ios::binary);
        if (!input.read(reinterpret_cast<char*>(bytes.data()), bytes.size())) {
            return false;
        }
    } else if (god) {
        std::uint64_t size = 0;
        if (!x360fs::image_read_file(source, "default.xex", 0, xex_2011_size, bytes, &size) ||
            size != xex_2011_size || bytes.size() != xex_2011_size) return false;
    } else if (!x360fs::disc_read_xex(source, xex_2011_size, bytes)) {
        return false;
    }
    constexpr auto table = MakeCrcTable();
    std::uint32_t crc = 0xFFFFFFFFu;
    for (const auto byte : bytes) {
        crc = (crc >> 8) ^ table[(crc ^ byte) & 0xFF];
    }
    return (crc ^ 0xFFFFFFFFu) == xex_2011_crc32;
}

class StagingDirectory {
public:
    explicit StagingDirectory(const fs::path& parent) : parent_(parent) {
        const fs::path candidate = parent / ("collection-media-" + std::to_string(std::random_device{}()));
        std::error_code error;
        if (fs::create_directory(candidate, error)) {
            path_ = candidate;
        }
    }

    ~StagingDirectory() {
        if (path_.empty()) {
            return;
        }
        std::error_code error;
        const fs::path resolved = fs::canonical(path_, error);
        if (!error && resolved == path_ && resolved.parent_path() == parent_) {
            fs::remove_all(resolved, error);
        }
    }

    StagingDirectory(const StagingDirectory&) = delete;
    StagingDirectory& operator=(const StagingDirectory&) = delete;

    const fs::path& path() const { return path_; }
    void release() { path_.clear(); }

private:
    fs::path parent_;
    fs::path path_;
};

} // namespace

bool IsGamesOnDemand(const fs::path& source) {
    return x360fs::detect(source) == x360fs::SourceKind::GodContainer;
}

Inspection Inspect(const fs::path& source, int expected_year) {
    std::error_code ec;
    const auto status = fs::status(source, ec);
    const bool directory = fs::is_directory(status) && fs::is_regular_file(source / "default.xex", ec);
    fs::path resolved;
    const bool god = !directory && x360fs::detect(source, &resolved) == x360fs::SourceKind::GodContainer;
    x360fs::XexInfo info;
    std::vector<std::uint8_t> header;
    const bool readable = directory
        ? x360fs::read_xex_info(source / "default.xex", info)
        : god ? x360fs::image_read_file(resolved, "default.xex", 0, 1u << 20, header) &&
                x360fs::parse_xex_info(header.data(), header.size(), info)
        : fs::is_regular_file(status) && x360fs::disc_xex_info(source, info);
    if (!readable) {
        return {0, 0, 0, "The Xbox 360 default.xex could not be read from this image, SVOD or game folder."};
    }
    const auto revision = std::find_if(std::begin(revisions), std::end(revisions),
        [&](const Revision& value) { return value.title_id == info.title_id; });
    if (revision == std::end(revisions)) {
        return {0, info.title_id, info.media_id, "The Xbox 360 title ID is absent from the collection."};
    }
    Inspection result{revision->year, info.title_id, info.media_id, {}, god};
    if (expected_year && expected_year != revision->year) {
        result.error = "This copy is for SvR " + std::to_string(revision->year) + ".";
    } else if ((revision->media_id && info.media_id != revision->media_id) ||
               (revision->year == 2011 && !Matches2011(god ? resolved : source, directory, god))) {
        result.error = "This copy differs from the revision documented by the port.";
    }
    return result;
}

bool ExtractIso(const fs::path& iso, const fs::path& new_destination,
                int expected_year, std::string& error) {
    std::error_code ec;
    const Inspection inspection = Inspect(iso, expected_year);
    if (!inspection) {
        error = inspection.error;
        return false;
    }
    if (!inspection.games_on_demand && !fs::is_regular_file(iso, ec)) {
        error = "Extraction requires a disc image file.";
        return false;
    }

    const auto absolute_destination = fs::absolute(new_destination, ec);
    if (ec || absolute_destination.filename().empty() || absolute_destination.filename() == "." ||
        absolute_destination.filename() == "..") {
        error = "Choose a new installation directory.";
        return false;
    }
    const auto parent = fs::canonical(absolute_destination.parent_path(), ec);
    if (ec || !fs::is_directory(parent, ec)) {
        error = "The installation parent directory does not exist.";
        return false;
    }
    const auto destination = parent / absolute_destination.filename();
    if (fs::symlink_status(destination, ec).type() != fs::file_type::not_found) {
        error = "The installation directory already exists or cannot be inspected.";
        return false;
    }
    StagingDirectory stage(parent);
    if (stage.path().empty()) {
        error = "Could not create the local extraction directory.";
        return false;
    }
    fs::path resolved;
    const bool extracted_ok = inspection.games_on_demand
        ? x360fs::detect(iso, &resolved) == x360fs::SourceKind::GodContainer &&
          x360fs::extract_god(resolved, stage.path(), {}, nullptr, error)
        : x360fs::extract_disc(iso, stage.path(), {}, nullptr, error);
    if (!extracted_ok) {
        if (error.empty()) error = "Could not read the selected Xbox 360 image.";
        return false;
    }
    const auto extracted = Inspect(stage.path(), inspection.year);
    if (!extracted || extracted.media_id != inspection.media_id) {
        error = "The extracted disc data failed revision validation.";
        return false;
    }
    fs::rename(stage.path(), destination, ec);
    if (ec) {
        error = "Could not publish the extracted installation directory.";
        return false;
    }
    stage.release();
    error.clear();
    return true;
}

} // namespace collection_media
