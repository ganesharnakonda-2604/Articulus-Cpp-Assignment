# Articulus C++ Assignment

## Overview
This assignment contains two independent C++ programs developed using Visual Studio and OpenGL/GLUT.

## Problem 1 – Circle Rasterization
- Displays a 20 × 20 grid of points.
- Allows the user to draw a circle using mouse dragging.
- Selects representative grid points around the circle.
- Displays the original circle in blue and inner and outer circles in red.
- Resets the previous result when a new circle is drawn.

## Problem 2 – Best-Fit Circle
- Displays a 20 × 20 grid of points.
- Allows grid points to be selected and deselected using the mouse.
- Press G to calculate and display the best-fit circle.
- Press C to clear all selected points.
- Uses the least-squares method and Gaussian elimination with partial pivoting.
- Uses coordinate normalization to improve numerical stability.
- Handles insufficient and degenerate point selections.

## Controls

### Problem 1
- Mouse down and drag: Draw a circle.
- Mouse release: Complete circle rasterization.

### Problem 2
- Left mouse click: Select or deselect a grid point.
- G: Calculate the best-fit circle.
- C: Clear selections and the fitted circle.
- Esc: Exit the application.

## Development Environment
- Language: C++
- IDE: Microsoft Visual Studio
- Graphics library: OpenGL / GLUT

## Testing
Both programs were built and tested. Tests included grid display, mouse interaction, circle drawing, circle fitting, clearing selections, insufficient points, and collinear points.