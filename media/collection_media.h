#pragma once

#include <cstdint>
#include <filesystem>
#include <string>

namespace collection_media {

struct Inspection {
    int year = 0;
    std::uint32_t title_id = 0;
    std::uint32_t media_id = 0;
    std::string error;
    bool games_on_demand = false;

    explicit operator bool() const { return year != 0 && error.empty(); }
};

// Accepts ISO, Games on Demand (SVOD), or an extracted game directory.
// expected_year=0 identifies any supported title.
Inspection Inspect(const std::filesystem::path& source, int expected_year = 0);
bool IsGamesOnDemand(const std::filesystem::path& source);

// Extracts into a new, local directory. An existing destination is never merged.
bool ExtractIso(const std::filesystem::path& iso,
                const std::filesystem::path& new_destination,
                int expected_year, std::string& error);

} // namespace collection_media
