#include "hil/tumftm_track.hpp"

#include <format>
#include <fstream>
#include <stdexcept>
#include <string>

namespace {
double parse_number(const std::string& text, std::size_t line_number)
{
    std::size_t consumed = 0;
    double value = 0.0;
    try {
        value = std::stod(text, &consumed);
    } catch (const std::logic_error&) {
        consumed = 0;
    }
    if (consumed == 0 || consumed != text.size()) {
        throw std::runtime_error(std::format("line {}: '{}' is not a number", line_number, text));
    }
    return value;
}
} // namespace

std::vector<hil::Point> hil::tumftm::parse_track(std::istream& in)
{
    std::vector<hil::Point> points;
    std::string line;
    std::size_t line_number = 0;
    while (std::getline(in, line)) {
        ++line_number;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line.front() == '#') continue;
        const std::size_t first = line.find(',');
        if (first == std::string::npos) {
            throw std::runtime_error(std::format("line {}: expected at least x,y but found '{}'", line_number, line));
        }
        const std::size_t second = line.find(',', first + 1);
        const double x = parse_number(line.substr(0, first), line_number);
        const double y = parse_number(line.substr(first + 1, second - first - 1), line_number);
        points.push_back(hil::Point{.x = x, .y = y});
    }
    if (points.empty()) {
        throw std::runtime_error("track contains no points");
    }
    return points;
}

std::vector<hil::Point> hil::tumftm::load_track(const std::filesystem::path& path)
{
    std::ifstream file(path);
    if (!file) throw std::runtime_error(std::format("file at path {} could not be opened", path.string()));
    return parse_track(file);
}
