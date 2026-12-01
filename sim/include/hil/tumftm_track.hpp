#pragma once

#include "hil/geometry.hpp"

#include <filesystem>
#include <istream>
#include <vector>

namespace hil::tumftm
{
    /**
     * Parses a track in the TUM FTM racetrack-database format: one point per line
     * as x_m,y_m,w_tr_right_m,w_tr_left_m. Lines starting with '#' and empty lines
     * are skipped. Only x and y are used.
     * @throws std::runtime_error on a malformed line or if no points were found
     */
    std::vector<Point> parse_track(std::istream& in);

    /**
     * Opens the file and parses it with parse_track.
     * @throws std::runtime_error if the file cannot be opened, or as parse_track
     */
    std::vector<Point> load_track(const std::filesystem::path& path);
} // namespace hil::tumftm
