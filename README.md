# Badminton-Courtline-Detection

This project is motified based on [tennis-court-detection](https://github.com/gchlebus/tennis-court-detection).
Original version is applicable to **OpenCV 3.X**, this version modifies some syntax and is applicable to **OpenCV 4.X**, and **does not require installing conan**, directly linking to the system's own OpenCV

## Install CMake & OpenCV
```
sudo apt update
sudo apt install libopencv-dev
sudo apt install cmake
```

## Installation instructions
```
./build.sh
```
or
```
mkdir build && cd build
cmake ..
cmake --build .
```

## Usage
```
./detect -i image/court.png -f -p 16 white image/tmp.txt
```
### Descriptions of usage(Descriptions can be found while command is imcomplete)
```
./detect input_format input_path court_type num_threads color_format [output_path]

        input_format:  -i input an image file.
                       -v input an video file.
          input_path:  path to an input file.
          court_type:  -f input full court image.
                       -h input half court image.
         num_threads:  -p num_of_threads
        color_format:  color of court line.
         output_path:  path to an output file where the xy court point coordinates will be written.
                         This argument is optional. If not present, then a window with the result will be opened.

```

