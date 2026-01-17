This project implements a basic **CPU ray tracer** in C++, based on the book *Ray Tracing in One Weekend*. 
It supports spheres, cubes, materials (diffuse, metal, dielectric), camera, and generates images in the PPM format.

## Requirements

*   **C++ Compiler** (g++)
*   **.ppm file reader** (nativilevy avilable on Linux)

## Usage

A `Makefile` is provided to automate the build and execution process

1. Compile the project:

    ```bash
    make
    ```

2. Run the ray tracer:

    ```bash
    ./image
    ```

3. Check the generated image:

    ```bash
    images.ppm   # on Linux, or use any PPM viewer
    ```

## TODO
* Multi-threading 
* Support for more shapes, textures, or acceleration structures


