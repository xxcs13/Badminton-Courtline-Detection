# Usage and current behavior

This document describes the existing implementation. The repository reorganization does not change the C++ source, arguments, detection settings, or output behavior.

## Command-line arguments

```text
./build/detect input_format input_path court_type -p num_threads color_format [output_path]
```

| Argument | Values | Purpose |
| --- | --- | --- |
| `input_format` | `-i`, `-v` | Read an image or one frame from a video. |
| `input_path` | File path | Input image or video; supply your own media. |
| `court_type` | `-f`, `-h` | Fit a full- or half-court model. |
| `-p num_threads` | For example, `-p 16` | Requested thread count for the fitter. Parallel execution depends on compiler OpenMP support and build flags. |
| `color_format` | `white`, `yellow` | Line-color mode; `yellow` enables a hue adjustment. |
| `output_path` | Optional file path | Intended coordinate output path; see the existing issue below. |

Use the argument order exactly as shown. The current parser checks the argument count but does not fully validate flags or the thread count.

## Processing and display

1. Image mode loads the input image. Video mode seeks to zero-based frame index `300` and reads that frame; it does not process the whole video.
2. The frame is resized to `512 x 512` for detection and fitting.
3. The fitted model is mapped back to the original frame dimensions.
4. Without an output argument, the program displays the result, prints corner coordinates, and saves an annotated image as `a.png` in the current working directory.
5. With an output argument, the program displays the result before writing coordinates. This mode still needs a graphical environment.

## Existing coordinate-export issue

The optional output path is at `argv[7]`, but the current `app/main.cpp` uses `argv[5]` (the thread-count string) as the output filename. For example, supplying `-p 16 white result.txt` writes to a file named `16` in the current working directory instead of `result.txt` after the result window is dismissed.

`TennisCourtModel::writeToFile` writes four transformed corner points, one `x;y` pair per line. This document records the existing behavior; the source is preserved unchanged in this structural cleanup.

## Source map

| Location | Responsibility |
| --- | --- |
| `app/main.cpp` | Arguments, media loading, pipeline execution, and output. |
| `src/CourtLinePixelDetector.cpp` | Line-pixel detection and color preprocessing. |
| `src/CourtLineCandidateDetector.cpp` | Hough line extraction and candidate refinement. |
| `src/TennisCourtFitter.cpp` | Candidate grouping and court-model fitting. |
| `src/TennisCourtModel.cpp` | Court geometry, scoring, transforms, and drawing. |
| `src/Line.cpp`, `src/geometry.cpp` | Line representation and geometry helpers. |
| `src/GlobalParameters.cpp` | Shared detection constants. |
| `src/DebugHelpers.cpp`, `src/TimeMeasurement.cpp` | Display, debugging, and timing helpers. |
| `include/` | Matching headers for the implementations in `src/`. |
| `bindings/court_detect_wrapper.cpp` | C entry points for the white-line pixel detector; not a complete court-fitting API. |
