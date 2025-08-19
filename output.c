#include <stdio.h>
#include <GL/glut.h>
#include <GL/gl.h>
#include <math.h>

typedef struct { float x, y, z; } Vector3;

// Global storage for vectors to visualize
#define MAX_VECTORS 100
Vector3 vectors_to_draw[MAX_VECTORS];
int vector_colors[MAX_VECTORS][3];
int vector_count = 0;
int current_color[3] = {255, 255, 255};

// Camera control globals
float camera_distance = 10.0;
float camera_theta = 45.0;   // horizontal angle in degrees
float camera_phi = 30.0;     // vertical angle in degrees
int mouse_prev_x = 0;
int mouse_prev_y = 0;
int mouse_button_pressed = 0;

void graphics_draw_vector(Vector3 v);
void graphics_set_color(int r, int g, int b);
void init_graphics();
void display();
Vector3 cross_product(Vector3 a, Vector3 b);
float dot_product(Vector3 a, Vector3 b);

void graphics_visualize_vector_add(Vector3 a, Vector3 b, Vector3 result);
void graphics_visualize_vector_sub(Vector3 a, Vector3 b, Vector3 result);
void graphics_visualize_scalar_mult(float scalar, Vector3 v, Vector3 result);
void graphics_visualize_dot_product(Vector3 a, Vector3 b, float result);
Vector3 cross_product(Vector3 a, Vector3 b) {
  Vector3 result;
  result.x = a.y * b.z - a.z * b.y;
  result.y = a.z * b.x - a.x * b.z;
  result.z = a.x * b.y - a.y * b.x;
  return result;
}

float dot_product(Vector3 a, Vector3 b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}

void graphics_visualize_vector_add(Vector3 a, Vector3 b, Vector3 result) {
    // Save original color
    int saved_color[3] = {current_color[0], current_color[1], current_color[2]};

    // Draw first vector in red
    graphics_set_color(255, 0, 0);
    graphics_draw_vector(a);

    // Draw second vector in green
    graphics_set_color(0, 255, 0);
    graphics_draw_vector(b);

    // Draw result in blue
    graphics_set_color(0, 0, 255);
    graphics_draw_vector(result);

    // Restore original color
    graphics_set_color(saved_color[0], saved_color[1], saved_color[2]);

    printf("Vector addition: (%0.2f, %0.2f, %0.2f) + (%0.2f, %0.2f, %0.2f) = (%0.2f, %0.2f, %0.2f)\n",
           a.x, a.y, a.z, b.x, b.y, b.z, result.x, result.y, result.z);
}

void graphics_visualize_vector_sub(Vector3 a, Vector3 b, Vector3 result) {
    // Save original color
    int saved_color[3] = {current_color[0], current_color[1], current_color[2]};

    // Draw first vector in red
    graphics_set_color(255, 0, 0);
    graphics_draw_vector(a);

    // Draw second vector in green
    graphics_set_color(0, 255, 0);
    graphics_draw_vector(b);

    // Draw result in cyan
    graphics_set_color(0, 255, 255);
    graphics_draw_vector(result);

    // Restore original color
    graphics_set_color(saved_color[0], saved_color[1], saved_color[2]);

    printf("Vector subtraction: (%0.2f, %0.2f, %0.2f) - (%0.2f, %0.2f, %0.2f) = (%0.2f, %0.2f, %0.2f)\n",
           a.x, a.y, a.z, b.x, b.y, b.z, result.x, result.y, result.z);
}

void graphics_visualize_scalar_mult(float scalar, Vector3 v, Vector3 result) {
    // Save original color
    int saved_color[3] = {current_color[0], current_color[1], current_color[2]};

    // Draw original vector in green
    graphics_set_color(0, 255, 0);
    graphics_draw_vector(v);

    // Draw scaled vector in orange
    graphics_set_color(255, 165, 0);
    graphics_draw_vector(result);

    // Restore original color
    graphics_set_color(saved_color[0], saved_color[1], saved_color[2]);

    printf("Scalar multiplication: %0.2f * (%0.2f, %0.2f, %0.2f) = (%0.2f, %0.2f, %0.2f)\n",
           scalar, v.x, v.y, v.z, result.x, result.y, result.z);
}

void graphics_visualize_dot_product(Vector3 a, Vector3 b, float result) {
    // Save original color
    int saved_color[3] = {current_color[0], current_color[1], current_color[2]};

    // Draw first vector in red
    graphics_set_color(255, 0, 0);
    graphics_draw_vector(a);

    // Draw second vector in green
    graphics_set_color(0, 255, 0);
    graphics_draw_vector(b);

    // Restore original color
    graphics_set_color(saved_color[0], saved_color[1], saved_color[2]);

    printf("Dot product: (%0.2f, %0.2f, %0.2f) . (%0.2f, %0.2f, %0.2f) = %0.2f\n",
           a.x, a.y, a.z, b.x, b.y, b.z, result);
}

void graphics_draw_vector(Vector3 v) {
    // Check for overflow
    if (vector_count >= MAX_VECTORS) {
        printf("WARNING: Maximum vector limit reached (%d). Cannot add more vectors.\n", MAX_VECTORS);
        return;
    }
    // Store the vector and current color for rendering
    vectors_to_draw[vector_count] = v;
    vector_colors[vector_count][0] = current_color[0];
    vector_colors[vector_count][1] = current_color[1];
    vector_colors[vector_count][2] = current_color[2];
    printf("Adding vector #%d: (%0.2f, %0.2f, %0.2f) with color: (%d,%d,%d)\n",
           vector_count, v.x, v.y, v.z,
           current_color[0], current_color[1], current_color[2]);
    vector_count++;
    glutPostRedisplay();
}

void graphics_set_color(int r, int g, int b) {
    current_color[0] = r;
    current_color[1] = g;
    current_color[2] = b;
}

void init_graphics() {
    // Set up the projection matrix
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, 1.0, 0.1, 100.0);
    
    // Set up lighting (simple ambient light)
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    float ambient[] = {0.5, 0.5, 0.5, 1.0};
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
}

void average(Vector3 v) { printf("Average called\n"); }
void max(Vector3 v) { printf("Max called\n"); }
void min(Vector3 v) { printf("Min called\n"); }
void histogram(Vector3 v) { printf("Histogram called\n"); }
void plot(Vector3 v) { printf("Plot called\n"); }

void update_camera() {
    // Convert spherical coordinates to Cartesian
    float theta_rad = camera_theta * M_PI / 180.0;
    float phi_rad = camera_phi * M_PI / 180.0;
    
    float camera_x = camera_distance * sin(phi_rad) * cos(theta_rad);
    float camera_y = camera_distance * cos(phi_rad);
    float camera_z = camera_distance * sin(phi_rad) * sin(theta_rad);
    
    // Update the view
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(camera_x, camera_y, camera_z,  // Camera position
              0.0, 0.0, 0.0,  // Look at point
              0.0, 1.0, 0.0); // Up vector
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    // Set up the view with our camera controls
    update_camera();
    
    // Draw the coordinate axes first
    glDisable(GL_LIGHTING);  // Disable lighting for axes
    glLineWidth(3.0);        // Thicker lines
    glBegin(GL_LINES);
    // X axis (red)
    glColor3f(1.0, 0.0, 0.0);
    glVertex3f(0.0, 0.0, 0.0);
    glVertex3f(3.0, 0.0, 0.0);
    
    // Y axis (green)
    glColor3f(0.0, 1.0, 0.0);
    glVertex3f(0.0, 0.0, 0.0);
    glVertex3f(0.0, 3.0, 0.0);
    
    // Z axis (blue)
    glColor3f(0.0, 0.0, 1.0);
    glVertex3f(0.0, 0.0, 0.0);
    glVertex3f(0.0, 0.0, 3.0);
    glEnd();
    
    // Draw grid
    glLineWidth(1.0);
    glColor3f(0.4, 0.4, 0.4); // Medium gray
    glBegin(GL_LINES);
    for (int i = -5; i <= 5; i++) {
        glVertex3f(i, 0, -5);
        glVertex3f(i, 0, 5);
        
        glVertex3f(-5, 0, i);
        glVertex3f(5, 0, i);
    }
    glEnd();
    
    // Draw all stored vectors
    static int last_vector_count = -1;
    if (last_vector_count != vector_count) {
        printf("Drawing %d vectors...\n", vector_count);
        last_vector_count = vector_count;
    }
    for (int i = 0; i < vector_count; i++) {
        // Set the color
        glColor3f(vector_colors[i][0]/255.0f, vector_colors[i][1]/255.0f, vector_colors[i][2]/255.0f);
        
        // Draw the vector as a line
        glLineWidth(4.0);
        glBegin(GL_LINES);
        glVertex3f(0.0, 0.0, 0.0);
        glVertex3f(vectors_to_draw[i].x, vectors_to_draw[i].y, vectors_to_draw[i].z);
        glEnd();
        
        // Draw a sphere at the end of each vector
        glPushMatrix();
        glTranslatef(vectors_to_draw[i].x, vectors_to_draw[i].y, vectors_to_draw[i].z);
        glutSolidSphere(0.15, 10, 10);
        glPopMatrix();
    }
    
    glutSwapBuffers();
}

void mouse_wheel(int button, int dir, int x, int y) {
    if (button == 4) {
        // Zoom out
        camera_distance *= 1.1f;
        if (camera_distance > 50.0f) camera_distance = 50.0f;
    } else if (button == 3) {
        // Zoom in
        camera_distance *= 0.9f;
        if (camera_distance < 2.0f) camera_distance = 2.0f;
    }
    glutPostRedisplay();
}

void mouse_motion(int x, int y) {
    if (mouse_button_pressed) {
        // Calculate the mouse movement
        int dx = x - mouse_prev_x;
        int dy = y - mouse_prev_y;
        
        // Update camera angles based on mouse movement
        camera_theta += dx * 0.5f;
        camera_phi += dy * 0.5f;
        
        // Constrain phi to avoid gimbal lock
        if (camera_phi < 5.0f) camera_phi = 5.0f;
        if (camera_phi > 175.0f) camera_phi = 175.0f;
        
        mouse_prev_x = x;
        mouse_prev_y = y;
        
        glutPostRedisplay();
    }
}

void mouse_button(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            mouse_button_pressed = 1;
            mouse_prev_x = x;
            mouse_prev_y = y;
        } else {
            mouse_button_pressed = 0;
        }
    } else if (button == 3 || button == 4) {
        // Mouse wheel handling for zoom
        mouse_wheel(button, (button == 3) ? 1 : -1, x, y);
    }
}

void keyboard(unsigned char key, int x, int y) {
    switch(key) {
        case 27: // ESC
        case 'q':
        case 'Q':
            exit(0);
            break;
        case 'w': // Zoom in
        case 'W':
            camera_distance *= 0.9f;
            if(camera_distance < 2.0f) camera_distance = 2.0f;
            break;
        case 's': // Zoom out
        case 'S':
            camera_distance *= 1.1f;
            if(camera_distance > 50.0f) camera_distance = 50.0f;
            break;
        case 'r': // Reset camera
        case 'R':
            camera_distance = 10.0f;
            camera_theta = 45.0f;
            camera_phi = 30.0f;
            break;
    }
    glutPostRedisplay();
}

void special_keys(int key, int x, int y) {
    switch(key) {
        case GLUT_KEY_LEFT:
            camera_theta -= 5.0f;
            break;
        case GLUT_KEY_RIGHT:
            camera_theta += 5.0f;
            break;
        case GLUT_KEY_UP:
            camera_phi -= 5.0f;
            if(camera_phi < 5.0f) camera_phi = 5.0f;
            break;
        case GLUT_KEY_DOWN:
            camera_phi += 5.0f;
            if(camera_phi > 175.0f) camera_phi = 175.0f;
            break;
    }
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    printf("\n==== Vector Visualization Started ====\n\n");
    
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("3D Vector Visualization");
    
    // Set up callbacks
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(special_keys);
    glutMouseFunc(mouse_button);
    glutMotionFunc(mouse_motion);
    
    // Enable depth testing for proper 3D rendering
    glEnable(GL_DEPTH_TEST);
    
    // Initialize the graphics setup
    init_graphics();
    
    printf("OpenGL initialization complete\n");
    printf("[ESC or Q] to exit\n\n");
    
    // User code starts here
float num0 = 3.000000;
float num1 = 0.000000;
float num2 = 0.000000;
Vector3 vec_literal3 = {num0, num1, num2};
Vector3 v1 = vec_literal3;
float num4 = 0.000000;
float num5 = 3.000000;
float num6 = 0.000000;
Vector3 vec_literal7 = {num4, num5, num6};
Vector3 v2 = vec_literal7;
float num8 = 0.000000;
float num9 = 0.000000;
float num10 = 3.000000;
Vector3 vec_literal11 = {num8, num9, num10};
Vector3 v3 = vec_literal11;
float num12 = 255.000000;
float num13 = 0.000000;
float num14 = 0.000000;
graphics_set_color(num12, num13, num14);
graphics_draw_vector(v1);
float num15 = 0.000000;
float num16 = 255.000000;
float num17 = 0.000000;
graphics_set_color(num15, num16, num17);
graphics_draw_vector(v2);
float num18 = 0.000000;
float num19 = 0.000000;
float num20 = 255.000000;
graphics_set_color(num18, num19, num20);
graphics_draw_vector(v3);
Vector3 temp21 = {v1.x + v2.x, v1.y + v2.y, v1.z + v2.z};
graphics_visualize_vector_add(v1, v2, temp21);
Vector3 sum = temp21;
float num22 = 255.000000;
float num23 = 255.000000;
float num24 = 0.000000;
graphics_set_color(num22, num23, num24);
graphics_draw_vector(sum);
Vector3 temp25 = {v1.x - v3.x, v1.y - v3.y, v1.z - v3.z};
Vector3 diff = temp25;
float num26 = 255.000000;
float num27 = 0.000000;
float num28 = 255.000000;
graphics_set_color(num26, num27, num28);
graphics_draw_vector(diff);
float num29 = 1.500000;
Vector3 temp30 = {num29 * v1.x, num29 * v1.y, num29 * v1.z};
Vector3 scaled1 = temp30;
float num31 = 0.000000;
float num32 = 255.000000;
float num33 = 255.000000;
graphics_set_color(num31, num32, num33);
graphics_draw_vector(scaled1);
float num34 = 2.000000;
Vector3 temp35 = {v2.x * num34, v2.y * num34, v2.z * num34};
Vector3 scaled2 = temp35;
float num36 = 128.000000;
float num37 = 128.000000;
float num38 = 0.000000;
graphics_set_color(num36, num37, num38);
graphics_draw_vector(scaled2);
float num39 = 2.000000;
Vector3 temp40 = {v3.x / num39, v3.y / num39, v3.z / num39};
Vector3 divided = temp40;
float num41 = 128.000000;
float num42 = 0.000000;
float num43 = 128.000000;
graphics_set_color(num41, num42, num43);
graphics_draw_vector(divided);
float temp44 = v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
// Dot product of v1 and v2
float dot1 = temp44;
Vector3 temp45 = {dot1 * v2.x, dot1 * v2.y, dot1 * v2.z};
Vector3 final = temp45;
float num46 = 128.000000;
float num47 = 32.000000;
float num48 = 128.000000;
graphics_set_color(num46, num47, num48);
graphics_draw_vector(final);
    // User code ends here

    printf("\n===== Camera Controls =====\n");
    printf("W/S or mouse wheel: Zoom in/out\n");
    printf("Left mouse + drag: Rotate camera\n");
    printf("Arrow keys: Rotate camera\n");
    printf("R: Reset camera\n");
    printf("ESC/Q: Exit\n\n");
    glutMainLoop();
    return 0;
}
