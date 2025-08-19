#include "codegen.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>

#define MAX_VECTORS 100

static FILE* out = NULL;
static char if_block_buffer[1024] = {0};
static char else_block_buffer[1024] = {0};
static FILE* original_out = NULL;

static int current_color[3] = {255, 255, 255}; // Default to white

void init_codegen(const char* filename) {
    out = fopen(filename, "w");
    if (!out) {
        perror("Could not open output file");
        exit(1);
    }

    fprintf(out, "#include <stdio.h>\n");
    fprintf(out, "#include <GL/glut.h>\n");
    fprintf(out, "#include <GL/gl.h>\n");
    fprintf(out, "#include <math.h>\n\n");

    // Vector definition
    fprintf(out, "typedef struct { float x, y, z; } Vector3;\n\n");

    // Add vector storage
    fprintf(out, "// Global storage for vectors to visualize\n");
    fprintf(out, "#define MAX_VECTORS 100\n");
    fprintf(out, "Vector3 vectors_to_draw[MAX_VECTORS];\n");
    fprintf(out, "int vector_colors[MAX_VECTORS][3];\n");
    fprintf(out, "int vector_count = 0;\n");
    fprintf(out, "int current_color[3] = {255, 255, 255};\n\n");
    
    fprintf(out, "// Camera control globals\n");
    fprintf(out, "float camera_distance = 10.0;\n");
    fprintf(out, "float camera_theta = 45.0;   // horizontal angle in degrees\n");
    fprintf(out, "float camera_phi = 30.0;     // vertical angle in degrees\n");
    fprintf(out, "int mouse_prev_x = 0;\n");
    fprintf(out, "int mouse_prev_y = 0;\n");
    fprintf(out, "int mouse_button_pressed = 0;\n\n");
    
    // Function declarations
    fprintf(out, "void graphics_draw_vector(Vector3 v);\n");
    fprintf(out, "void graphics_set_color(int r, int g, int b);\n");
    fprintf(out, "void init_graphics();\n");
    fprintf(out, "void display();\n");
    fprintf(out, "Vector3 cross_product(Vector3 a, Vector3 b);\n");
    fprintf(out, "float dot_product(Vector3 a, Vector3 b);\n\n");
    // Add after line 24 (after existing function declarations)
    fprintf(out, "void graphics_visualize_vector_add(Vector3 a, Vector3 b, Vector3 result);\n");
    fprintf(out, "void graphics_visualize_vector_sub(Vector3 a, Vector3 b, Vector3 result);\n");
    fprintf(out, "void graphics_visualize_scalar_mult(float scalar, Vector3 v, Vector3 result);\n");
    fprintf(out, "void graphics_visualize_dot_product(Vector3 a, Vector3 b, float result);\n");
    
    // Helper functions
    fprintf(out, "Vector3 cross_product(Vector3 a, Vector3 b) {\n");
    fprintf(out, "  Vector3 result;\n");
    fprintf(out, "  result.x = a.y * b.z - a.z * b.y;\n");
    fprintf(out, "  result.y = a.z * b.x - a.x * b.z;\n");
    fprintf(out, "  result.z = a.x * b.y - a.y * b.x;\n");
    fprintf(out, "  return result;\n");
    fprintf(out, "}\n\n");

    fprintf(out, "float dot_product(Vector3 a, Vector3 b) {\n");
    fprintf(out, "  return a.x * b.x + a.y * b.y + a.z * b.z;\n");
    fprintf(out, "}\n\n");

    fprintf(out, "void graphics_visualize_vector_add(Vector3 a, Vector3 b, Vector3 result) {\n");
    fprintf(out, "    // Save original color\n");
    fprintf(out, "    int saved_color[3] = {current_color[0], current_color[1], current_color[2]};\n\n");
    fprintf(out, "    // Draw first vector in red\n");
    fprintf(out, "    graphics_set_color(255, 0, 0);\n");
    fprintf(out, "    graphics_draw_vector(a);\n\n");
    fprintf(out, "    // Draw second vector in green\n");
    fprintf(out, "    graphics_set_color(0, 255, 0);\n");
    fprintf(out, "    graphics_draw_vector(b);\n\n");
    fprintf(out, "    // Draw result in blue\n");
    fprintf(out, "    graphics_set_color(0, 0, 255);\n");
    fprintf(out, "    graphics_draw_vector(result);\n\n");
    fprintf(out, "    // Restore original color\n");
    fprintf(out, "    graphics_set_color(saved_color[0], saved_color[1], saved_color[2]);\n\n");
    fprintf(out, "    printf(\"Vector addition: (%%0.2f, %%0.2f, %%0.2f) + (%%0.2f, %%0.2f, %%0.2f) = (%%0.2f, %%0.2f, %%0.2f)\\n\",\n");
    fprintf(out, "           a.x, a.y, a.z, b.x, b.y, b.z, result.x, result.y, result.z);\n");
    fprintf(out, "}\n\n");
    
    fprintf(out, "void graphics_visualize_vector_sub(Vector3 a, Vector3 b, Vector3 result) {\n");
    fprintf(out, "    // Save original color\n");
    fprintf(out, "    int saved_color[3] = {current_color[0], current_color[1], current_color[2]};\n\n");
    fprintf(out, "    // Draw first vector in red\n");
    fprintf(out, "    graphics_set_color(255, 0, 0);\n");
    fprintf(out, "    graphics_draw_vector(a);\n\n");
    fprintf(out, "    // Draw second vector in green\n");
    fprintf(out, "    graphics_set_color(0, 255, 0);\n");
    fprintf(out, "    graphics_draw_vector(b);\n\n");
    fprintf(out, "    // Draw result in cyan\n");
    fprintf(out, "    graphics_set_color(0, 255, 255);\n");
    fprintf(out, "    graphics_draw_vector(result);\n\n");
    fprintf(out, "    // Restore original color\n");
    fprintf(out, "    graphics_set_color(saved_color[0], saved_color[1], saved_color[2]);\n\n");
    fprintf(out, "    printf(\"Vector subtraction: (%%0.2f, %%0.2f, %%0.2f) - (%%0.2f, %%0.2f, %%0.2f) = (%%0.2f, %%0.2f, %%0.2f)\\n\",\n");
    fprintf(out, "           a.x, a.y, a.z, b.x, b.y, b.z, result.x, result.y, result.z);\n");
    fprintf(out, "}\n\n");
    
    fprintf(out, "void graphics_visualize_scalar_mult(float scalar, Vector3 v, Vector3 result) {\n");
    fprintf(out, "    // Save original color\n");
    fprintf(out, "    int saved_color[3] = {current_color[0], current_color[1], current_color[2]};\n\n");
    fprintf(out, "    // Draw original vector in green\n");
    fprintf(out, "    graphics_set_color(0, 255, 0);\n");
    fprintf(out, "    graphics_draw_vector(v);\n\n");
    fprintf(out, "    // Draw scaled vector in orange\n");
    fprintf(out, "    graphics_set_color(255, 165, 0);\n");
    fprintf(out, "    graphics_draw_vector(result);\n\n");
    fprintf(out, "    // Restore original color\n");
    fprintf(out, "    graphics_set_color(saved_color[0], saved_color[1], saved_color[2]);\n\n");
    fprintf(out, "    printf(\"Scalar multiplication: %%0.2f * (%%0.2f, %%0.2f, %%0.2f) = (%%0.2f, %%0.2f, %%0.2f)\\n\",\n");
    fprintf(out, "           scalar, v.x, v.y, v.z, result.x, result.y, result.z);\n");
    fprintf(out, "}\n\n");
    
    fprintf(out, "void graphics_visualize_dot_product(Vector3 a, Vector3 b, float result) {\n");
    fprintf(out, "    // Save original color\n");
    fprintf(out, "    int saved_color[3] = {current_color[0], current_color[1], current_color[2]};\n\n");
    fprintf(out, "    // Draw first vector in red\n");
    fprintf(out, "    graphics_set_color(255, 0, 0);\n");
    fprintf(out, "    graphics_draw_vector(a);\n\n");
    fprintf(out, "    // Draw second vector in green\n");
    fprintf(out, "    graphics_set_color(0, 255, 0);\n");
    fprintf(out, "    graphics_draw_vector(b);\n\n");
    fprintf(out, "    // Restore original color\n");
    fprintf(out, "    graphics_set_color(saved_color[0], saved_color[1], saved_color[2]);\n\n");
    fprintf(out, "    printf(\"Dot product: (%%0.2f, %%0.2f, %%0.2f) . (%%0.2f, %%0.2f, %%0.2f) = %%0.2f\\n\",\n");
    fprintf(out, "           a.x, a.y, a.z, b.x, b.y, b.z, result);\n");
    fprintf(out, "}\n\n");

    fprintf(out, "void graphics_draw_vector(Vector3 v) {\n");
    fprintf(out, "    // Check for overflow\n");
    fprintf(out, "    if (vector_count >= MAX_VECTORS) {\n");
    fprintf(out, "        printf(\"WARNING: Maximum vector limit reached (%%d). Cannot add more vectors.\\n\", MAX_VECTORS);\n");
    fprintf(out, "        return;\n");
    fprintf(out, "    }\n");
    fprintf(out, "    // Store the vector and current color for rendering\n");
    fprintf(out, "    vectors_to_draw[vector_count] = v;\n");
    fprintf(out, "    vector_colors[vector_count][0] = current_color[0];\n");
    fprintf(out, "    vector_colors[vector_count][1] = current_color[1];\n");
    fprintf(out, "    vector_colors[vector_count][2] = current_color[2];\n");
    fprintf(out, "    printf(\"Adding vector #%%d: (%%0.2f, %%0.2f, %%0.2f) with color: (%%d,%%d,%%d)\\n\",\n");
    fprintf(out, "           vector_count, v.x, v.y, v.z,\n");
    fprintf(out, "           current_color[0], current_color[1], current_color[2]);\n");
    fprintf(out, "    vector_count++;\n");
    fprintf(out, "    glutPostRedisplay();\n");
    fprintf(out, "}\n\n");

    fprintf(out, "void graphics_set_color(int r, int g, int b) {\n");
    fprintf(out, "    current_color[0] = r;\n");
    fprintf(out, "    current_color[1] = g;\n");
    fprintf(out, "    current_color[2] = b;\n");
    fprintf(out, "}\n\n");

    fprintf(out, "void init_graphics() {\n");
    fprintf(out, "    // Set up the projection matrix\n");
    fprintf(out, "    glClearColor(0.0, 0.0, 0.0, 1.0);\n");
    fprintf(out, "    glMatrixMode(GL_PROJECTION);\n");
    fprintf(out, "    glLoadIdentity();\n");
    fprintf(out, "    gluPerspective(45.0, 1.0, 0.1, 100.0);\n");
    fprintf(out, "    \n");
    fprintf(out, "    // Set up lighting (simple ambient light)\n");
    fprintf(out, "    glEnable(GL_LIGHTING);\n");
    fprintf(out, "    glEnable(GL_LIGHT0);\n");
    fprintf(out, "    float ambient[] = {0.5, 0.5, 0.5, 1.0};\n");
    fprintf(out, "    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);\n");
    fprintf(out, "}\n\n");
    
    // Visualization functions
    fprintf(out, "void average(Vector3 v) { printf(\"Average called\\n\"); }\n");
    fprintf(out, "void max(Vector3 v) { printf(\"Max called\\n\"); }\n");
    fprintf(out, "void min(Vector3 v) { printf(\"Min called\\n\"); }\n");
    fprintf(out, "void histogram(Vector3 v) { printf(\"Histogram called\\n\"); }\n");
    fprintf(out, "void plot(Vector3 v) { printf(\"Plot called\\n\"); }\n\n");

    fprintf(out, "void update_camera() {\n");
    fprintf(out, "    // Convert spherical coordinates to Cartesian\n");
    fprintf(out, "    float theta_rad = camera_theta * M_PI / 180.0;\n");
    fprintf(out, "    float phi_rad = camera_phi * M_PI / 180.0;\n");
    fprintf(out, "    \n");
    fprintf(out, "    float camera_x = camera_distance * sin(phi_rad) * cos(theta_rad);\n");
    fprintf(out, "    float camera_y = camera_distance * cos(phi_rad);\n");
    fprintf(out, "    float camera_z = camera_distance * sin(phi_rad) * sin(theta_rad);\n");
    fprintf(out, "    \n");
    fprintf(out, "    // Update the view\n");
    fprintf(out, "    glMatrixMode(GL_MODELVIEW);\n");
    fprintf(out, "    glLoadIdentity();\n");
    fprintf(out, "    gluLookAt(camera_x, camera_y, camera_z,  // Camera position\n");
    fprintf(out, "              0.0, 0.0, 0.0,  // Look at point\n");
    fprintf(out, "              0.0, 1.0, 0.0); // Up vector\n");
    fprintf(out, "}\n\n");

    // OpenGL display function
    fprintf(out, "void display() {\n");
    fprintf(out, "    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);\n");
    fprintf(out, "    \n");
    fprintf(out, "    // Set up the view with our camera controls\n");
    fprintf(out, "    update_camera();\n");
    fprintf(out, "    \n");
    fprintf(out, "    // Draw the coordinate axes first\n");
    fprintf(out, "    glDisable(GL_LIGHTING);  // Disable lighting for axes\n");
    fprintf(out, "    glLineWidth(3.0);        // Thicker lines\n");
    fprintf(out, "    glBegin(GL_LINES);\n");
    fprintf(out, "    // X axis (red)\n");
    fprintf(out, "    glColor3f(1.0, 0.0, 0.0);\n");
    fprintf(out, "    glVertex3f(0.0, 0.0, 0.0);\n");
    fprintf(out, "    glVertex3f(3.0, 0.0, 0.0);\n");
    fprintf(out, "    \n");
    fprintf(out, "    // Y axis (green)\n");
    fprintf(out, "    glColor3f(0.0, 1.0, 0.0);\n");
    fprintf(out, "    glVertex3f(0.0, 0.0, 0.0);\n");
    fprintf(out, "    glVertex3f(0.0, 3.0, 0.0);\n");
    fprintf(out, "    \n");
    fprintf(out, "    // Z axis (blue)\n");
    fprintf(out, "    glColor3f(0.0, 0.0, 1.0);\n");
    fprintf(out, "    glVertex3f(0.0, 0.0, 0.0);\n");
    fprintf(out, "    glVertex3f(0.0, 0.0, 3.0);\n");
    fprintf(out, "    glEnd();\n");
    fprintf(out, "    \n");
    fprintf(out, "    // Draw grid\n");
    fprintf(out, "    glLineWidth(1.0);\n");
    fprintf(out, "    glColor3f(0.4, 0.4, 0.4); // Medium gray\n");
    fprintf(out, "    glBegin(GL_LINES);\n");
    fprintf(out, "    for (int i = -5; i <= 5; i++) {\n");
    fprintf(out, "        glVertex3f(i, 0, -5);\n");
    fprintf(out, "        glVertex3f(i, 0, 5);\n");
    fprintf(out, "        \n");
    fprintf(out, "        glVertex3f(-5, 0, i);\n");
    fprintf(out, "        glVertex3f(5, 0, i);\n");
    fprintf(out, "    }\n");
    fprintf(out, "    glEnd();\n");
    fprintf(out, "    \n");
    fprintf(out, "    // Draw all stored vectors\n");
    fprintf(out, "    static int last_vector_count = -1;\n");
    fprintf(out, "    if (last_vector_count != vector_count) {\n");
    fprintf(out, "        printf(\"Drawing %%d vectors...\\n\", vector_count);\n");
    fprintf(out, "        last_vector_count = vector_count;\n");
    fprintf(out, "    }\n");
    fprintf(out, "    for (int i = 0; i < vector_count; i++) {\n");
    fprintf(out, "        // Set the color\n");
    fprintf(out, "        glColor3f(vector_colors[i][0]/255.0f, vector_colors[i][1]/255.0f, vector_colors[i][2]/255.0f);\n");
    fprintf(out, "        \n");
    fprintf(out, "        // Draw the vector as a line\n");
    fprintf(out, "        glLineWidth(4.0);\n");
    fprintf(out, "        glBegin(GL_LINES);\n");
    fprintf(out, "        glVertex3f(0.0, 0.0, 0.0);\n");
    fprintf(out, "        glVertex3f(vectors_to_draw[i].x, vectors_to_draw[i].y, vectors_to_draw[i].z);\n");
    fprintf(out, "        glEnd();\n");
    fprintf(out, "        \n");
    fprintf(out, "        // Draw a sphere at the end of each vector\n");
    fprintf(out, "        glPushMatrix();\n");
    fprintf(out, "        glTranslatef(vectors_to_draw[i].x, vectors_to_draw[i].y, vectors_to_draw[i].z);\n");
    fprintf(out, "        glutSolidSphere(0.15, 10, 10);\n");
    fprintf(out, "        glPopMatrix();\n");
    fprintf(out, "    }\n");
    fprintf(out, "    \n");
    fprintf(out, "    glutSwapBuffers();\n");
    fprintf(out, "}\n\n");

    fprintf(out, "void mouse_wheel(int button, int dir, int x, int y) {\n");
    fprintf(out, "    if (button == 4) {\n");
    fprintf(out, "        // Zoom out\n");
    fprintf(out, "        camera_distance *= 1.1f;\n");
    fprintf(out, "        if (camera_distance > 50.0f) camera_distance = 50.0f;\n");
    fprintf(out, "    } else if (button == 3) {\n");
    fprintf(out, "        // Zoom in\n");
    fprintf(out, "        camera_distance *= 0.9f;\n");
    fprintf(out, "        if (camera_distance < 2.0f) camera_distance = 2.0f;\n");
    fprintf(out, "    }\n");
    fprintf(out, "    glutPostRedisplay();\n");
    fprintf(out, "}\n\n");  

    fprintf(out, "void mouse_motion(int x, int y) {\n");
    fprintf(out, "    if (mouse_button_pressed) {\n");
    fprintf(out, "        // Calculate the mouse movement\n");
    fprintf(out, "        int dx = x - mouse_prev_x;\n");
    fprintf(out, "        int dy = y - mouse_prev_y;\n");
    fprintf(out, "        \n");
    fprintf(out, "        // Update camera angles based on mouse movement\n");
    fprintf(out, "        camera_theta += dx * 0.5f;\n");
    fprintf(out, "        camera_phi += dy * 0.5f;\n");
    fprintf(out, "        \n");
    fprintf(out, "        // Constrain phi to avoid gimbal lock\n");
    fprintf(out, "        if (camera_phi < 5.0f) camera_phi = 5.0f;\n");
    fprintf(out, "        if (camera_phi > 175.0f) camera_phi = 175.0f;\n");
    fprintf(out, "        \n");
    fprintf(out, "        mouse_prev_x = x;\n");
    fprintf(out, "        mouse_prev_y = y;\n");
    fprintf(out, "        \n");
    fprintf(out, "        glutPostRedisplay();\n");
    fprintf(out, "    }\n");
    fprintf(out, "}\n\n");

    fprintf(out, "void mouse_button(int button, int state, int x, int y) {\n");
    fprintf(out, "    if (button == GLUT_LEFT_BUTTON) {\n");
    fprintf(out, "        if (state == GLUT_DOWN) {\n");
    fprintf(out, "            mouse_button_pressed = 1;\n");
    fprintf(out, "            mouse_prev_x = x;\n");
    fprintf(out, "            mouse_prev_y = y;\n");
    fprintf(out, "        } else {\n");
    fprintf(out, "            mouse_button_pressed = 0;\n");
    fprintf(out, "        }\n");
    fprintf(out, "    } else if (button == 3 || button == 4) {\n");
    fprintf(out, "        // Mouse wheel handling for zoom\n");
    fprintf(out, "        mouse_wheel(button, (button == 3) ? 1 : -1, x, y);\n");
    fprintf(out, "    }\n");
    fprintf(out, "}\n\n");

    fprintf(out, "void keyboard(unsigned char key, int x, int y) {\n");
    fprintf(out, "    switch(key) {\n");
    fprintf(out, "        case 27: // ESC\n");
    fprintf(out, "        case 'q':\n");
    fprintf(out, "        case 'Q':\n");
    fprintf(out, "            exit(0);\n");
    fprintf(out, "            break;\n");
    fprintf(out, "        case 'w': // Zoom in\n");
    fprintf(out, "        case 'W':\n");
    fprintf(out, "            camera_distance *= 0.9f;\n");
    fprintf(out, "            if(camera_distance < 2.0f) camera_distance = 2.0f;\n");
    fprintf(out, "            break;\n");
    fprintf(out, "        case 's': // Zoom out\n");
    fprintf(out, "        case 'S':\n");
    fprintf(out, "            camera_distance *= 1.1f;\n");
    fprintf(out, "            if(camera_distance > 50.0f) camera_distance = 50.0f;\n");
    fprintf(out, "            break;\n");
    fprintf(out, "        case 'r': // Reset camera\n");
    fprintf(out, "        case 'R':\n");
    fprintf(out, "            camera_distance = 10.0f;\n");
    fprintf(out, "            camera_theta = 45.0f;\n");
    fprintf(out, "            camera_phi = 30.0f;\n");
    fprintf(out, "            break;\n");
    fprintf(out, "    }\n");
    fprintf(out, "    glutPostRedisplay();\n");
    fprintf(out, "}\n\n");

    fprintf(out, "void special_keys(int key, int x, int y) {\n");
    fprintf(out, "    switch(key) {\n");
    fprintf(out, "        case GLUT_KEY_LEFT:\n");
    fprintf(out, "            camera_theta -= 5.0f;\n");
    fprintf(out, "            break;\n");
    fprintf(out, "        case GLUT_KEY_RIGHT:\n");
    fprintf(out, "            camera_theta += 5.0f;\n");
    fprintf(out, "            break;\n");
    fprintf(out, "        case GLUT_KEY_UP:\n");
    fprintf(out, "            camera_phi -= 5.0f;\n");
    fprintf(out, "            if(camera_phi < 5.0f) camera_phi = 5.0f;\n");
    fprintf(out, "            break;\n");
    fprintf(out, "        case GLUT_KEY_DOWN:\n");
    fprintf(out, "            camera_phi += 5.0f;\n");
    fprintf(out, "            if(camera_phi > 175.0f) camera_phi = 175.0f;\n");
    fprintf(out, "            break;\n");
    fprintf(out, "    }\n");
    fprintf(out, "    glutPostRedisplay();\n");
    fprintf(out, "}\n\n");
    
    // Start the main function
    fprintf(out, "int main(int argc, char** argv) {\n");
    fprintf(out, "    printf(\"\\n==== Vector Visualization Started ====\\n\\n\");\n");
    fprintf(out, "    \n");
    fprintf(out, "    glutInit(&argc, argv);\n");
    fprintf(out, "    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);\n");
    fprintf(out, "    glutInitWindowSize(800, 600);\n");
    fprintf(out, "    glutInitWindowPosition(100, 100);\n");
    fprintf(out, "    glutCreateWindow(\"3D Vector Visualization\");\n");
    fprintf(out, "    \n");
    fprintf(out, "    // Set up callbacks\n");
    fprintf(out, "    glutDisplayFunc(display);\n");
    fprintf(out, "    glutKeyboardFunc(keyboard);\n");
    fprintf(out, "    glutSpecialFunc(special_keys);\n");
    fprintf(out, "    glutMouseFunc(mouse_button);\n");
    fprintf(out, "    glutMotionFunc(mouse_motion);\n");
    fprintf(out, "    \n");
    fprintf(out, "    // Enable depth testing for proper 3D rendering\n");
    fprintf(out, "    glEnable(GL_DEPTH_TEST);\n");
    fprintf(out, "    \n");
    fprintf(out, "    // Initialize the graphics setup\n");
    fprintf(out, "    init_graphics();\n");
    fprintf(out, "    \n");
    fprintf(out, "    printf(\"OpenGL initialization complete\\n\");\n");
    fprintf(out, "    printf(\"[ESC or Q] to exit\\n\\n\");\n");
    fprintf(out, "    \n");
    fprintf(out, "    // User code starts here\n");
}

void emit_line(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vfprintf(out, fmt, args);
    fprintf(out, "\n");
    va_end(args);
}

void start_block_capture() {
    // Store the original output file
    original_out = out;
    
    // Clear the if block buffer
    memset(if_block_buffer, 0, sizeof(if_block_buffer));
    
    // Create a temporary file that writes to if_block_buffer
    out = fmemopen(if_block_buffer, sizeof(if_block_buffer) - 1, "w");
    if (!out) {
        fprintf(stderr, "Error creating memory file for if block\n");
        out = original_out;
    }
}

void start_else_block() {
    // Close the if block buffer file
    if (out != original_out) {
        fclose(out);
    }
    
    // Clear the else block buffer
    memset(else_block_buffer, 0, sizeof(else_block_buffer));
    
    // Create a temporary file that writes to else_block_buffer
    out = fmemopen(else_block_buffer, sizeof(else_block_buffer) - 1, "w");
    if (!out) {
        fprintf(stderr, "Error creating memory file for else block\n");
        out = original_out;
    }
}

void emit_if_else(const char* condition) {
    // Close the else block buffer file
    if (out != original_out) {
        fclose(out);
    }
    
    // Restore the original output file
    out = original_out;
    
    // Emit the if-else with the captured blocks
    fprintf(out, "if (%s) {\n", condition);
    fprintf(out, "%s", if_block_buffer);
    fprintf(out, "} else {\n");
    fprintf(out, "%s", else_block_buffer);
    fprintf(out, "}\n");
}

void emit_raw_code(const char* code) {
    // Simply emit the raw code directly to the output file
    fprintf(out, "%s\n", code);
}

void close_codegen() {
    if (out) {
        fprintf(out, "    // User code ends here\n\n");
        fprintf(out, "    printf(\"\\n===== Camera Controls =====\\n\");\n");
        fprintf(out, "    printf(\"W/S or mouse wheel: Zoom in/out\\n\");\n");
        fprintf(out, "    printf(\"Left mouse + drag: Rotate camera\\n\");\n");
        fprintf(out, "    printf(\"Arrow keys: Rotate camera\\n\");\n");
        fprintf(out, "    printf(\"R: Reset camera\\n\");\n");
        fprintf(out, "    printf(\"ESC/Q: Exit\\n\\n\");\n");
        fprintf(out, "    glutMainLoop();\n");
        fprintf(out, "    return 0;\n");
        fprintf(out, "}\n");
        fclose(out);
    }
}
