# N-body Simulation (Barnes-Hut CPU)

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

This project is now focused on **Barnes-Hut octree simulation on CPU** with two modes:

- **Sequential** (`-m seq`)
- **OpenMP parallel** (`-m par`)

Rendering is done with OpenGL (GLFW + GLAD), while physics runs on CPU.

![Simulation Showcase](media/overview.gif)

## What changed in this version

- Old multi-version pipeline (`-v 1..7`) has been removed.
- GPU compute-shader solver path has been removed.
- CLI now switches between Barnes-Hut CPU modes with `-m`.
- Built-in benchmark mode added via `-b` (auto-close after N iterations).
- Python benchmark script generates speedup graph + matrix.

## Controls

| Key/Input      | Action                     |
|----------------|----------------------------|
| Esc            | Close the program          |
| Space          | Pause/start simulation     |
| Mouse scroll   | Zoom in/out                |
| Click and drag | Move camera                |
| B              | Toggle bloom               |
| I              | Increase bloom intensity   |
| D              | Decrease bloom intensity   |
| Q              | Toggle point size          |

## Build and Run

### Windows (MSYS2 UCRT64)

Requirements:
- `cmake`
- `mingw32-make`
- `g++` with OpenMP
- Python (for benchmark script only)

Build:

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH
cd "C:\Users\Satya Sheel Shekhar\N-body"
mkdir build
cd build
cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
mingw32-make -j8
```

Run interactive:

```powershell
.\N-body.exe -m seq -i 2 -n 4000 -t 0.0035 -s 40.0
.\N-body.exe -m par -i 2 -n 4000 -t 0.0035 -s 40.0
```

Run benchmark-style (auto-close after fixed iterations):

```powershell
.\N-body.exe -m seq -i 2 -n 4000 -t 0.0035 -s 40.0 -b 1200
.\N-body.exe -m par -i 2 -n 4000 -t 0.0035 -s 40.0 -b 1200
```

### Linux

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j
./N-body -m par -i 2 -n 4000 -t 0.0035 -s 40.0
```

## Program Arguments

- `-m seq|par` : solver mode (`par` default)
- `-i <1..6>` : initialization
- `-n <int>` : number of particles
- `-t <float>` : time step
- `-s <float>` : squared softening
- `-f <path>` : particle file initialization
- `-b <int>` : benchmark iterations (auto-close after N simulation iterations)

Example:

```bash
./N-body -m par -i 2 -n 4000 -t 0.0035 -s 40.0 -b 1200
```

## Available Initializations

- `-i 1` cube
- `-i 2` disk / galaxy
- `-i 3` equilateral triangle (3 particles)
- `-i 4` sphere surface
- `-i 5` ball
- `-i 6` cube surface

## Benchmark Script (Graph + Matrix)

Script: `scripts/benchmark_seq_vs_par.py`

Run:

```powershell
cd "C:\Users\Satya Sheel Shekhar\N-body"
python .\scripts\benchmark_seq_vs_par.py --exe .\build\N-body.exe --particles 4000 --repeats 1 --iterations 1200 --out-dir .\benchmark_results_test
```

Outputs:
- `seq_vs_par_matrix.csv`
- `frame_time_comparison.png` (**speedup graph**)
- `performance_matrix_heatmap.png`

## Notes

- Parallel mode should be faster for medium/high particle counts.
- Barnes-Hut uses approximation (`theta`), so speed and accuracy trade off.
- If you want algorithm details, read `BarnesHutExplained.md`.
