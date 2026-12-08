# Badminton Court-Line Detection

Badminton court-line detection in C++ using OpenCV 4.x. The project detects line pixels, extracts candidate lines, and fits a full- or half-court model to an image or a selected video frame.

Adapted from [gchlebus/tennis-court-detection](https://github.com/gchlebus/tennis-court-detection), with badminton court models and OpenCV 4.x compatibility. OpenCV is linked from the system installation; Conan is not required.

## Project structure

```text
.
|-- app/              # Command-line entry point (main.cpp)
|-- bindings/         # C wrapper for the line-pixel detector
|-- include/          # C++ headers
|-- src/              # Detection, court fitting, geometry, and utilities
|-- docs/
|   `-- usage.md      # Arguments and current behavior
|-- CMakeLists.txt    # Builds the detect executable
|-- build.sh          # Original build helper (recreates build/)
`-- README.md
```

The existing `TennisCourtModel` and `TennisCourtFitter` names are retained from the original implementation. The wrapper source is included in the executable; this build does not produce a separate shared library.

## Build

Requirements: CMake 3.16 or newer, a C++11 compiler, and OpenCV 4.x development files. The fitter contains OpenMP directives and includes `omp.h`; use a toolchain that provides that header. The current CMake configuration does not explicitly enable OpenMP.

On Ubuntu/Debian:

```sh
sudo apt update
sudo apt install build-essential cmake libopencv-dev
git clone https://github.com/xxcs13/Badminton-Courtline-Detection.git
cd Badminton-Courtline-Detection
cmake -S . -B build
cmake --build build
```

If CMake cannot locate OpenCV, pass `-DOpenCV_DIR=/path/to/opencv/cmake` when configuring.

Alternatively, run `sh build.sh` from the repository root. This original helper deletes and recreates `build/` on every run.

## Run

Run from the repository root with your own input image or video; sample media is not included.

```sh
# Full court, white lines, display the result
./build/detect -i /path/to/court.png -f -p 16 white

# Half court, yellow lines, display the result
./build/detect -i /path/to/court.png -h -p 16 yellow

# Full court, selected frame from a video
./build/detect -v /path/to/match.mp4 -f -p 16 white
```

The current program opens an OpenCV result window, so a graphical environment is needed. Video mode reads frame index **300**. The optional output-file argument has an existing indexing issue; see [usage and current limitations](docs/usage.md) before using coordinate export.

## Acknowledgments

Based on the court detection work in [gchlebus/tennis-court-detection](https://github.com/gchlebus/tennis-court-detection). Original author and copyright notices are preserved in the source files.
