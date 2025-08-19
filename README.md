# WIZUALL: A 3D Vector Visualization Language

WIZUALL is a domain-specific language designed for mathematical vector operations and 3D visualization. This project includes a compiler that transforms WIZUALL source code into C with OpenGL-based visualization capabilities.

## Overview

WIZUALL allows users to:
- Define and manipulate 3D vectors
- Perform vector operations (addition, subtraction, scaling, dot product)
- Visualize vectors and operations in an interactive 3D environment
- Use conditional logic and loops for more complex computations
- Apply different colors to vectors for better visual distinction

## Project Structure

- `lexer.l`: Flex-based lexical analyzer for tokenizing WIZUALL code
- `parser.y`: Bison-based parser that implements the grammar rules
- `symbol_table.c/h`: Symbol table for variable tracking and type checking
- `codegen.c/h`: Code generator that translates parsed code to C with OpenGL
- `tokens.h`: Token definitions for the lexer and parser
- `Makefile`: Build automation for compiling the WIZUALL compiler and generated output
- `test.wzl`: Example WIZUALL code showcasing vector operations

## Language Features

### Data Types
- `scalar`: Floating-point numbers for single values
- `vector`: 3D vectors represented as [x, y, z] coordinates

### Operators
- `+`: Vector addition or scalar addition
- `-`: Vector subtraction or scalar subtraction
- `*`: Scalar-vector multiplication or scalar-scalar multiplication
- `/`: Vector division by scalar
- `.`: Dot product between two vectors

### Control Flow
- `if-else` statements for conditional execution
- `while` loops for repeated execution
- `for` loops for iterative computations

### Vector Visualization
- `set_color(r, g, b)`: Set color for subsequent vector drawing (RGB values 0-255)
- `draw_vector(v)`: Draw a vector in 3D space

### Vector Operation Visualization
- Automatic visualization of vector addition with color-coded operands and result
- Visualization of scalar multiplication with original and scaled vectors
- Visual representation of vector subtraction
- Dot product visualization showing the contributing vectors

## 3D Visualization Environment

### Coordinate System
- 3D coordinate axes (X: red, Y: green, Z: blue)
- Reference grid in the XZ plane
- Spheres at vector endpoints for better visibility

### Interactive Controls

#### Keyboard Controls
- `W/S`: Zoom camera in/out
- `Arrow Keys`: Rotate camera (up/down/left/right)
- `R`: Reset camera to default position
- `ESC` or `Q`: Exit the visualization

#### Mouse Controls
- `Left Mouse + Drag`: Rotate the camera around the scene
- `Mouse Wheel`: Zoom in/out

### Camera System
The visualization uses a spherical coordinate camera system that allows:
- Adjustable distance from the origin (zoom)
- Rotation around the horizontal plane (theta)
- Elevation above/below the horizon (phi)

## Building and Running

### Prerequisites
- GCC compiler
- Flex (lexical analyzer generator)
- Bison (parser generator)
- OpenGL libraries (GL, GLU, GLUT)

### Building the Compiler
```bash
make clean
make
```

### Compiling and Running WIZUALL Code
```bash
# Compile a WIZUALL file
./wiz < your_program.wzl

# Compile and run the generated OpenGL visualization
make run
```

## Example Programs

### Basic Vectors and Addition
```
vector v1 = [3, 0, 0];
vector v2 = [0, 3, 0]; 

set_color(255, 0, 0);
draw_vector(v1);

set_color(0, 255, 0);
draw_vector(v2);

vector sum = v1 + v2;
set_color(0, 0, 255);
draw_vector(sum);
```

### Conditional Vector Drawing
```
scalar condition = 1;
if (condition) {
    set_color(255, 0, 0);  // Red if true
} else {
    set_color(0, 0, 255);  // Blue if false
}
draw_vector(v);
```

### Vector Operations
```
vector v1 = [3, 0, 0];
vector v2 = [0, 3, 0]; 
vector v3 = [0, 0, 3];

// Draw base vectors
set_color(255, 0, 0);
draw_vector(v1);
set_color(0, 255, 0);
draw_vector(v2);
set_color(0, 0, 255);
draw_vector(v3);

// Vector addition
vector sum = v1 + v2;
set_color(255, 255, 0);
draw_vector(sum);

// Vector subtraction
vector diff = v1 - v3;
set_color(255, 0, 255);
draw_vector(diff);

// Scalar multiplication
vector scaled = 1.5 * v1;
set_color(0, 255, 255);
draw_vector(scaled);

// Dot product
scalar dot_val = v1 . v2;
```

### Output

```
==== Vector Visualization Started ====

OpenGL initialization complete
[ESC or Q] to exit

Adding vector #0: (3.00, 0.00, 0.00) with color: (255,0,0)
Adding vector #1: (0.00, 3.00, 0.00) with color: (0,255,0)
Adding vector #2: (0.00, 0.00, 3.00) with color: (0,0,255)
Adding vector #3: (3.00, 0.00, 0.00) with color: (255,0,0)
Adding vector #4: (0.00, 3.00, 0.00) with color: (0,255,0)
Adding vector #5: (3.00, 3.00, 0.00) with color: (0,0,255)
Vector addition: (3.00, 0.00, 0.00) + (0.00, 3.00, 0.00) = (3.00, 3.00, 0.00)
Adding vector #6: (3.00, 3.00, 0.00) with color: (255,255,0)
Adding vector #7: (3.00, 0.00, -3.00) with color: (255,0,255)
Adding vector #8: (4.50, 0.00, 0.00) with color: (0,255,255)
Adding vector #9: (0.00, 6.00, 0.00) with color: (128,128,0)
Adding vector #10: (0.00, 0.00, 1.50) with color: (128,0,128)
Adding vector #11: (0.00, 0.00, 0.00) with color: (128,32,128)

===== Camera Controls =====
W/S or mouse wheel: Zoom in/out
Left mouse + drag: Rotate camera
Arrow keys: Rotate camera
R: Reset camera
ESC/Q: Exit

Drawing 12 vectors...
```

![Alt text](opengl_output.png)

## Code Generation Details

The `codegen.c` file is the core of WIZUALL's functionality, responsible for converting the parsed language into executable C code with OpenGL visualization:

### Key Components:

1. **Vector Structure Definition**: Defines `Vector3` struct with x, y, z components for 3D vectors

2. **Visualization Functions**:
   - `graphics_draw_vector`: Draws a vector from origin to specified point
   - `graphics_set_color`: Sets current drawing color
   - `graphics_visualize_vector_add`: Visualizes vector addition with color-coding
   - `graphics_visualize_vector_sub`: Visualizes vector subtraction
   - `graphics_visualize_scalar_mult`: Shows scalar multiplication
   - `graphics_visualize_dot_product`: Illustrates dot product between vectors

3. **Camera Control System**:
   - Spherical coordinate system for intuitive navigation
   - Distance control for zooming (camera_distance)
   - Horizontal angle (camera_theta) and vertical angle (camera_phi)
   - Mouse and keyboard input handling for camera manipulation

4. **OpenGL Setup**:
   - Scene initialization with proper lighting
   - Coordinate axes and grid for spatial reference
   - Vector rendering with different colors
   - Sphere markers at vector endpoints

5. **Interactive Environment**:
   - Multiple camera control methods (keyboard, mouse)
   - Visual feedback for all vector operations
   - Proper perspective for 3D comprehension

6. **Code Generation Utilities**:
   - Variable declaration and initialization
   - Control flow generation (if-else, loops)
   - Expression handling for vector operations
   - Type checking for operations between scalars and vectors

## Implementation Notes

- Temporary variables are created to handle intermediate results in expressions
- Vector operations are translated into appropriate component-wise operations
- Special handling is implemented for different combinations of scalar and vector operands
- OpenGL callbacks are used to handle all user input and display updates

## Limitations

- Maximum of 100 vectors can be visualized simultaneously
- For complex expressions with many vectors, the visualization may become cluttered
- The camera system has limits to prevent gimbal lock (5° to 175° for phi)

## Future Extensions

- Cross product vector operation
- Matrix operations and transformations
- Animation capabilities for vector changes over time
- Improved labeling of vectors in the visualization
- Custom coordinate systems and scales