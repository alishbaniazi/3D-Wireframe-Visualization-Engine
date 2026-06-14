# 3D Wireframe Visualization Engine

A console-based **3D wireframe rendering engine** implemented entirely in **C++**. The project loads a geometric model from an input file, applies real-time 3D transformations, projects the scene onto a 2D plane using perspective projection, and renders the result as animated ASCII graphics.

The engine was built without relying on external graphics libraries, focusing instead on implementing the underlying mathematical and rendering algorithms from scratch.

---

## Features

* Real-time 3D animation
* Perspective projection (3D → 2D)
* Rotation about multiple axes
* Wireframe rendering
* Bresenham line rasterization algorithm
* Depth-based ASCII shading
* Dynamic scene loading from file
* Manual implementation of trigonometric functions using Taylor Series expansion
* Dynamic memory management

---

## Algorithms Used

* Taylor Series approximation for **sin(x)** and **cos(x)**
* 3D rotation matrices
* Perspective projection
* Bresenham's Line Drawing Algorithm
* Depth interpolation
* Custom file parser

---

## Technologies

* C++
* Object-Oriented Programming
* File Handling
* Dynamic Memory Allocation
* Mathematical Modeling
* Console Graphics

---

## Project Structure

* Scene loader
* Geometry parser
* Rotation module
* Projection module
* Rendering engine
* Screen buffer manager
* ASCII shading system

---

## How It Works

1. Read the scene description from an input file.
2. Parse vertices and edge connections.
3. Rotate the geometry about multiple axes.
4. Project 3D coordinates onto a 2D viewing plane.
5. Draw wireframe edges using Bresenham's algorithm.
6. Apply depth-based ASCII shading.
7. Continuously update and render the animation.

---

## Future Improvements

* Hidden surface removal
* Z-buffer implementation
* User-controlled camera movement
* Object scaling and translation
* Multiple object support
* Improved frame timing
* Color terminal rendering

---

## Sample Output

(Add screenshots or GIFs here.)

---

## Author

Developed as a C++ graphics programming project to explore computer graphics, mathematical modeling, and rendering algorithms.
