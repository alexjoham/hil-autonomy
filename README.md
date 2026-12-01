# hil-autonomy

Autonomous vehicle stack (estimator, controller, learned component) running on a Teensy 4.1, hardware-in-the-loop with a C++ simulator.

This repository is still work in progress!

## Building

Host build with tests (GCC or Clang):

```
cmake --workflow --preset debug
```

## Tracks

Tracks come from the [TUMFTM racetrack-database](https://github.com/TUMFTM/racetrack-database), included as a git submodule in `third_party/racetrack-database`. Fetch it with:

```
git submodule update --init third_party/racetrack-database
```

## Simulation

To run the simulation, pass a track from the database and an output path for the parsed track centerline:
```
./build/debug/sim/hil_sim third_party/racetrack-database/tracks/Spielberg.csv track.csv > run.csv
```

This writes the parsed track to `track.csv` and the simulation run to `run.csv`. To plot the run:

```
python3 tools/plot_run.py run.csv track.csv run.png
```

This creates `run.png`, which visualizes the driven path on the track.

Teensy 4.1 build: see [docs/teensy-toolchain.md](docs/teensy-toolchain.md).
