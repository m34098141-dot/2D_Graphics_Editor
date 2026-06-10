# 2D Graphics Editor in C

A menu-driven 2D Graphics Editor written in C that allows users to draw, modify, and delete shapes on a text-based 2D grid canvas. It uses standard command-line drawing (rasterization) algorithms to plot pixels.

## Features

- **Text-based Grid Canvas**: 20 rows by 50 columns initialized with `_` (underscores).
- **Core Shapes**:
  - **Lines**: Rendered using **Bresenham's Line Algorithm**.
  - **Circles**: Rendered using the **Midpoint Circle Algorithm**.
  - **Rectangles**: Axis-aligned shapes drawn using four connected boundary lines.
  - **Triangles**: Polygon shapes rendered by drawing lines between three vertices.
- **State Management**: Shapes are stored as dynamic entities (with coordinates and IDs) in memory. Modifying or deleting a shape triggers a clean redraw from the background to handle overlaps accurately.
- **Robust Command Line Input**: Standard console input handling with validation to prevent common trailing buffer issues in C.

## Getting Started

### Prerequisites
You need a C compiler (like GCC, Clang, or MSVC) installed on your system.

### Compilation
Compile the program using your compiler. For example, using GCC or Clang:
```bash
clang -Wall -Wextra -std=c99 main.c -o editor.exe
```

### Running the Editor
Run the executable:
```bash
./editor.exe
```

---

## How to Use the Menu

1. **Add a Shape**: Choose from Line, Rectangle, Circle, or Triangle, and enter the coordinates.
2. **Delete a Shape**: Removes a shape from the canvas by its ID and erases its trace (re-drawing remaining shapes).
3. **Modify a Shape**: Alter coordinates or dimensions of an active shape by referencing its ID.
4. **Display Canvas**: Show the current canvas state wrapped in borders with column and row numbers.
5. **List Active Shapes**: Display a structured table of all currently drawn shapes with their IDs and coordinates.
