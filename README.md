# 2D-CONTOUR-LINE-GENERATION
2D contour line generation from mathematical scalar fields using C programming, Marching Squares, ray marching and numerical interpolation.
# 2D Contour Line Generation Using C

## Project Overview

A computational mathematics and scientific visualization
project that generates 2D contour lines from mathematical
scalar fields using C programming.

## Mathematical Foundation

A contour line connects points having the same scalar value.

f(x, y) = k

where k represents a constant contour level.

## Algorithms Implemented

- Ray Marching
- Marching Squares
- Linear Interpolation
- Bresenham's Line Algorithm
- BMP Image Generation

## Technologies Used

- C Programming
- Numerical Methods
- Computational Mathematics
- Computer Graphics
- GCC Compiler

## Project Workflow

1. Define the mathematical scalar field.
2. Evaluate the scalar field over a 2D grid.
3. Identify contour intersections.
4. Calculate intersection points using interpolation.
5. Render contour lines.
6. Export the generated image in BMP format.

## Generated Output

![Contour Lines](contours.bmp)

[View generated contour image](contours.bmp)

## Compilation and Execution

Compile using GCC:

    gcc project.c -o project -lm

Run on Windows:

    .\project.exe

## Applications

- Geographic Information Systems (GIS)
- Scientific Visualization
- Terrain Mapping
- Engineering Simulations
- Computational Geometry
- Computer Graphics

## Future Scope

- 3D Isosurface Generation
- Marching Cubes Algorithm
- NVIDIA CUDA Integration
- Warp-Level Parallel Computing
- Real-Time GPU Visualization

## Author

**Anant Negi**

B.Tech Mathematics and Computing

University of Petroleum and Energy Studies (UPES)
