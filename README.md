# Shape Recognition and Object Measurement with OpenCV

This C++ application detects shapes in a single image and estimates their width and height in centimeters and area in square centimeters. It uses a reference object of known width to convert pixels to centimeters.

## Measurement results

These screenshots show earlier tests with a **2.03 cm reference coin**. The current code assumes a **2.00 cm** reference, so running it on the same photos would give slightly different measurements.

### Rectangle on a dark background

The program used the coin above the rectangle to estimate the rectangle's dimensions at **9.37 × 5.65 cm** and its area at **52.89 cm²**.

![A coin and rectangle outlined in blue, with the measured dimensions and area highlighted in the terminal](docs/results/rectangle.jpg)

### Two coins on a light background

The program detected both coins as circles. Using the upper coin for scale, it estimated the lower coin's width at **2.46 cm** and height at **2.52 cm**.

![Two coins labeled circle0 and circle1, with the measurements for both coins highlighted in the terminal](docs/results/coins.jpg)

## Build and run

You need CMake 3.15 or later, a C++14 compiler, and the OpenCV 4 C++ development libraries with GUI support.

Run these commands from the project root.

~~~sh
cmake -S . -B build
cmake --build build --config Release
~~~

If CMake cannot find OpenCV, add `-DOpenCV_DIR="path/to/directory"` to the first command. Use the directory containing `OpenCVConfig.cmake`.

On Windows with the Visual Studio generator, add the directory containing the OpenCV DLLs to `PATH`. Run the first command below to try the built-in demo or the second to analyze your own photo.

~~~powershell
.\build\Release\measure.exe
.\build\Release\measure.exe "photo.jpg"
~~~

With a single-configuration generator such as Ninja, run `./build/measure` from the project root.

## Try the demo

With no arguments, the program generates a white square and circle on a black background. The square should measure approximately 2 × 2 cm and the circle about 4.4 cm in diameter.

Hold the left mouse button and drag to select a region. The terminal reports `length` by dividing the number of nonzero edge pixels in the region by the number of pixels per centimeter. Treat this as a rough estimate of edge length. Edge thickness can make it an unreliable perimeter measurement.

Press any key in the image window to exit.

## Measure objects in a photo

1. Place the objects on the same flat surface and leave space between them.
2. Put a **2 cm × 2 cm reference square** near the upper-left corner, above the other objects.
3. Take the photo directly from above to minimize perspective distortion.

The program sorts contours by `x + 1000 * y`, where `x` and `y` are the coordinates of the top-left corner of each bounding box. It uses the first contour with an area of at least 1,000 square pixels for calibration. If another object comes first or the reference square is too small, the scale will be incorrect for every measurement.

## How it works

The program converts the image to grayscale, applies a Gaussian blur, detects edges with Canny, and uses morphological closing to fill small gaps. It fits a minimum-area rotated rectangle around each qualifying contour to estimate the object's dimensions.

It then approximates each contour as a polygon and counts its vertices.

| Vertices | Shape label |
| --- | --- |
| 3 | Triangle |
| 4–10 | Rectangle |
| 11 or more | Circle |

These rules can misclassify other polygons. For example, a pentagon receives the rectangle label. Shadows, perspective, and edge thickness can also affect the measurements.

## References

See [Reference.txt](Reference.txt) for the bibliography.
