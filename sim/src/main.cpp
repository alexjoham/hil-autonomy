#include "hil/geometry.hpp"
#include "hil/pure_pursuit.hpp"
#include "hil/tumftm_track.hpp"
#include "hil/vehicle.hpp"

#include <cmath>
#include <cstddef>
#include <exception>
#include <format>
#include <fstream>
#include <iostream>
#include <vector>

// Usage: hil_sim <input track> <output track.csv> > run.csv
// Reads a track in the TUM FTM racetrack-database format, drives one lap with
// pure pursuit, writes the track as x,y to the second file and the run to stdout.
int main(int argc, char* argv[])
{
    if (argc != 3) {
        std::cerr << "usage: hil_sim <input track> <output track.csv>\n";
        return 1;
    }

    std::vector<hil::Point> track;
    try {
        track = hil::tumftm::load_track(argv[1]);
    } catch (const std::exception& e) {
        std::cerr << "cannot load track: " << e.what() << '\n';
        return 1;
    }

    if (track.size() < 2) {
        std::cerr << "track needs at least 2 points\n";
        return 1;
    }

    std::ofstream track_file(argv[2]);
    if (!track_file) {
        std::cerr << "cannot open " << argv[2] << '\n';
        return 1;
    }
    track_file << "x,y\n";
    for (const hil::Point& p : track) {
        track_file << std::format("{},{}\n", p.x, p.y);
    }

    // Full-size car on a real circuit.
    const hil::VehicleParams params{.wheelbase = 3.0, .max_steering = 0.5};
    const double speed = 15.0;
    const double lookahead = 15.0;
    const double dt = 0.01;

    // Drive exactly one lap: the closed track length, including the segment from
    // the last point back to the first, divided by the speed.
    double lap_length = 0.0;
    for (std::size_t i = 0; i < track.size(); ++i) {
        lap_length += hil::distance(track[i], track[(i + 1) % track.size()]);
    }
    const double duration = lap_length / speed;

    // Start on point 0, pointing along the first segment.
    hil::VehicleState state{.x = track[0].x,
                            .y = track[0].y,
                            .heading = std::atan2(track[1].y - track[0].y, track[1].x - track[0].x),
                            .speed = speed};

    std::cout << "t,x,y,heading,speed,steering\n";
    const long steps = std::lround(duration / dt);
    for (long i = 0; i <= steps; ++i) {
        const double t = static_cast<double>(i) * dt;
        const double steering = hil::pure_pursuit(state, track, params, lookahead);
        std::cout << std::format("{},{},{},{},{},{}\n", t, state.x, state.y, state.heading, state.speed, steering);

        state = hil::step_euler(state, hil::VehicleInput{.steering = steering}, params, dt);
    }
}
