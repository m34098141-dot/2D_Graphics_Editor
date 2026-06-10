#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 50
#define HEIGHT 20
#define MAX_SHAPES 100

// Canvas representation
char canvas[HEIGHT][WIDTH];

// Enum for supported shapes
typedef enum {
    SHAPE_LINE = 1,
    SHAPE_RECTANGLE,
    SHAPE_CIRCLE,
    SHAPE_TRIANGLE
} ShapeType;

// Shape parameter structures
typedef struct {
    int x1, y1, x2, y2;
} LineParams;

typedef struct {
    int x1, y1, x2, y2;
} RectParams;

typedef struct {
    int cx, cy, r;
} CircleParams;

typedef struct {
    int x1, y1, x2, y2, x3, y3;
} TriParams;

// Shape object structure
typedef struct {
    int id;
    ShapeType type;
    union {
        LineParams line;
        RectParams rect;
        CircleParams circle;
        TriParams triangle;
    } u;
} Shape;

// Global shape collection
Shape shapes[MAX_SHAPES];
int shape_count = 0;
int next_id = 1;

// --- Helper Input Function ---
int get_input_int(const char *prompt, int *out_val, int min_val, int max_val) {
    char buf[128];
    int val;
    while (1) {
        printf("%s", prompt);
        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            return 0; // EOF
        }
        char extra;
        int n = sscanf(buf, "%d %c", &val, &extra);
        if (n == 1) {
            if (val >= min_val && val <= max_val) {
                *out_val = val;
                return 1;
            } else {
                printf("Error: Input must be in range [%d, %d].\n", min_val, max_val);
            }
        } else {
            printf("Error: Invalid integer. Please try again.\n");
        }
    }
}

// --- Canvas operations ---
void clear_canvas() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = '_';
        }
    }
}

void draw_pixel(int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = '*';
    }
}

// --- Drawing Algorithms ---

// Bresenham's Line Algorithm
void draw_line(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    while (1) {
        draw_pixel(x1, y1);
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
}

// Helper to plot symmetric circle points
void draw_circle_points(int cx, int cy, int x, int y) {
    draw_pixel(cx + x, cy + y);
    draw_pixel(cx - x, cy + y);
    draw_pixel(cx + x, cy - y);
    draw_pixel(cx - x, cy - y);
    draw_pixel(cx + y, cy + x);
    draw_pixel(cx - y, cy + x);
    draw_pixel(cx + y, cy - x);
    draw_pixel(cx - y, cy - x);
}

// Midpoint Circle Algorithm (Bresenham's Circle)
void draw_circle(int cx, int cy, int r) {
    if (r < 0) r = -r;
    int x = 0;
    int y = r;
    int d = 3 - 2 * r;
    draw_circle_points(cx, cy, x, y);
    while (y >= x) {
        x++;
        if (d > 0) {
            y--;
            d = d + 4 * (x - y) + 10;
        } else {
            d = d + 4 * x + 6;
        }
        draw_circle_points(cx, cy, x, y);
    }
}

// Draw rectangle by drawing boundary lines
void draw_rectangle(int x1, int y1, int x2, int y2) {
    draw_line(x1, y1, x2, y1);
    draw_line(x2, y1, x2, y2);
    draw_line(x2, y2, x1, y2);
    draw_line(x1, y2, x1, y1);
}

// Draw triangle by drawing 3 lines
void draw_triangle(int x1, int y1, int x2, int y2, int x3, int y3) {
    draw_line(x1, y1, x2, y2);
    draw_line(x2, y2, x3, y3);
    draw_line(x3, y3, x1, y1);
}

// Render all objects from the shapes list to the canvas
void render_all() {
    clear_canvas();
    for (int i = 0; i < shape_count; i++) {
        Shape s = shapes[i];
        switch (s.type) {
            case SHAPE_LINE:
                draw_line(s.u.line.x1, s.u.line.y1, s.u.line.x2, s.u.line.y2);
                break;
            case SHAPE_RECTANGLE:
                draw_rectangle(s.u.rect.x1, s.u.rect.y1, s.u.rect.x2, s.u.rect.y2);
                break;
            case SHAPE_CIRCLE:
                draw_circle(s.u.circle.cx, s.u.circle.cy, s.u.circle.r);
                break;
            case SHAPE_TRIANGLE:
                draw_triangle(s.u.triangle.x1, s.u.triangle.y1,
                              s.u.triangle.x2, s.u.triangle.y2,
                              s.u.triangle.x3, s.u.triangle.y3);
                break;
        }
    }
}

// Display canvas with a border and coordinate indices
void display_canvas() {
    printf("\n   ");
    for (int x = 0; x < WIDTH; x++) {
        if (x % 10 == 0) {
            printf("%d", (x / 10) % 10);
        } else {
            printf(" ");
        }
    }
    printf("\n   ");
    for (int x = 0; x < WIDTH; x++) {
        printf("%d", x % 10);
    }
    printf("\n");

    printf("  +");
    for (int x = 0; x < WIDTH; x++) printf("-");
    printf("+\n");

    for (int y = 0; y < HEIGHT; y++) {
        printf("%2d|", y);
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", canvas[y][x]);
        }
        printf("|\n");
    }

    printf("  +");
    for (int x = 0; x < WIDTH; x++) printf("-");
    printf("+\n\n");
}

// List active shapes
void print_shapes_list() {
    if (shape_count == 0) {
        printf("No objects currently in the list.\n");
        return;
    }
    printf("\n======================= Active Objects =======================\n");
    printf("%-5s | %-10s | %-40s\n", "ID", "Type", "Coordinates / Parameters");
    printf("--------------------------------------------------------------\n");
    for (int i = 0; i < shape_count; i++) {
        Shape s = shapes[i];
        switch (s.type) {
            case SHAPE_LINE:
                printf("%-5d | %-10s | Line: (%d, %d) to (%d, %d)\n",
                       s.id, "Line", s.u.line.x1, s.u.line.y1, s.u.line.x2, s.u.line.y2);
                break;
            case SHAPE_RECTANGLE:
                printf("%-5d | %-10s | Rect: Top-Left (%d, %d), Bottom-Right (%d, %d)\n",
                       s.id, "Rectangle", s.u.rect.x1, s.u.rect.y1, s.u.rect.x2, s.u.rect.y2);
                break;
            case SHAPE_CIRCLE:
                printf("%-5d | %-10s | Circle: Center (%d, %d), Radius %d\n",
                       s.id, "Circle", s.u.circle.cx, s.u.circle.cy, s.u.circle.r);
                break;
            case SHAPE_TRIANGLE:
                printf("%-5d | %-10s | Tri: (%d, %d), (%d, %d), (%d, %d)\n",
                       s.id, "Triangle", s.u.triangle.x1, s.u.triangle.y1,
                       s.u.triangle.x2, s.u.triangle.y2, s.u.triangle.x3, s.u.triangle.y3);
                break;
        }
    }
    printf("==============================================================\n");
}

// Menu action: Add Shape
void add_shape_menu() {
    if (shape_count >= MAX_SHAPES) {
        printf("Error: Canvas memory full. Cannot add more shapes.\n");
        return;
    }

    printf("\n--- Add a Shape ---\n");
    printf("1. Line\n");
    printf("2. Rectangle\n");
    printf("3. Circle\n");
    printf("4. Triangle\n");
    printf("5. Back to Main Menu\n");

    int type_choice;
    if (!get_input_int("Select shape type (1-5): ", &type_choice, 1, 5)) return;
    if (type_choice == 5) return;

    Shape s;
    s.id = next_id++;
    s.type = (ShapeType)type_choice;

    switch (s.type) {
        case SHAPE_LINE:
            printf("\nEnter Line Parameters:\n");
            get_input_int("  Start X (0-49): ", &s.u.line.x1, 0, WIDTH - 1);
            get_input_int("  Start Y (0-19): ", &s.u.line.y1, 0, HEIGHT - 1);
            get_input_int("  End X (0-49):   ", &s.u.line.x2, 0, WIDTH - 1);
            get_input_int("  End Y (0-19):   ", &s.u.line.y2, 0, HEIGHT - 1);
            break;
        case SHAPE_RECTANGLE:
            printf("\nEnter Rectangle Parameters:\n");
            get_input_int("  Top-Left X (0-49):     ", &s.u.rect.x1, 0, WIDTH - 1);
            get_input_int("  Top-Left Y (0-19):     ", &s.u.rect.y1, 0, HEIGHT - 1);
            get_input_int("  Bottom-Right X (0-49): ", &s.u.rect.x2, 0, WIDTH - 1);
            get_input_int("  Bottom-Right Y (0-19): ", &s.u.rect.y2, 0, HEIGHT - 1);
            break;
        case SHAPE_CIRCLE:
            printf("\nEnter Circle Parameters:\n");
            get_input_int("  Center X (0-49): ", &s.u.circle.cx, 0, WIDTH - 1);
            get_input_int("  Center Y (0-19): ", &s.u.circle.cy, 0, HEIGHT - 1);
            get_input_int("  Radius (1-50):   ", &s.u.circle.r, 1, 50);
            break;
        case SHAPE_TRIANGLE:
            printf("\nEnter Triangle Parameters:\n");
            get_input_int("  Vertex 1 X (0-49): ", &s.u.triangle.x1, 0, WIDTH - 1);
            get_input_int("  Vertex 1 Y (0-19): ", &s.u.triangle.y1, 0, HEIGHT - 1);
            get_input_int("  Vertex 2 X (0-49): ", &s.u.triangle.x2, 0, WIDTH - 1);
            get_input_int("  Vertex 2 Y (0-19): ", &s.u.triangle.y2, 0, HEIGHT - 1);
            get_input_int("  Vertex 3 X (0-49): ", &s.u.triangle.x3, 0, WIDTH - 1);
            get_input_int("  Vertex 3 Y (0-19): ", &s.u.triangle.y3, 0, HEIGHT - 1);
            break;
    }

    shapes[shape_count++] = s;
    printf("\nShape added successfully! (ID: %d)\n", s.id);
    render_all();
}

// Menu action: Delete Shape
void delete_shape_menu() {
    if (shape_count == 0) {
        printf("No shapes available to delete.\n");
        return;
    }

    print_shapes_list();
    int target_id;
    if (!get_input_int("Enter the ID of the shape to delete (0 to cancel): ", &target_id, 0, 9999)) return;
    if (target_id == 0) return;

    int found_idx = -1;
    for (int i = 0; i < shape_count; i++) {
        if (shapes[i].id == target_id) {
            found_idx = i;
            break;
        }
    }

    if (found_idx == -1) {
        printf("Error: Shape with ID %d not found.\n", target_id);
        return;
    }

    // Shift shapes to remove the target
    for (int i = found_idx; i < shape_count - 1; i++) {
        shapes[i] = shapes[i + 1];
    }
    shape_count--;

    printf("\nShape %d deleted successfully!\n", target_id);
    render_all();
}

// Menu action: Modify Shape
void modify_shape_menu() {
    if (shape_count == 0) {
        printf("No shapes available to modify.\n");
        return;
    }

    print_shapes_list();
    int target_id;
    if (!get_input_int("Enter the ID of the shape to modify (0 to cancel): ", &target_id, 0, 9999)) return;
    if (target_id == 0) return;

    int found_idx = -1;
    for (int i = 0; i < shape_count; i++) {
        if (shapes[i].id == target_id) {
            found_idx = i;
            break;
        }
    }

    if (found_idx == -1) {
        printf("Error: Shape with ID %d not found.\n", target_id);
        return;
    }

    Shape *s = &shapes[found_idx];
    printf("\nModifying Shape %d (%s):\n", s->id, 
           s->type == SHAPE_LINE ? "Line" :
           s->type == SHAPE_RECTANGLE ? "Rectangle" :
           s->type == SHAPE_CIRCLE ? "Circle" : "Triangle");

    switch (s->type) {
        case SHAPE_LINE:
            printf("Current: Start (%d, %d), End (%d, %d)\n", 
                   s->u.line.x1, s->u.line.y1, s->u.line.x2, s->u.line.y2);
            get_input_int("  New Start X (0-49): ", &s->u.line.x1, 0, WIDTH - 1);
            get_input_int("  New Start Y (0-19): ", &s->u.line.y1, 0, HEIGHT - 1);
            get_input_int("  New End X (0-49):   ", &s->u.line.x2, 0, WIDTH - 1);
            get_input_int("  New End Y (0-19):   ", &s->u.line.y2, 0, HEIGHT - 1);
            break;
        case SHAPE_RECTANGLE:
            printf("Current: Top-Left (%d, %d), Bottom-Right (%d, %d)\n",
                   s->u.rect.x1, s->u.rect.y1, s->u.rect.x2, s->u.rect.y2);
            get_input_int("  New Top-Left X (0-49):     ", &s->u.rect.x1, 0, WIDTH - 1);
            get_input_int("  New Top-Left Y (0-19):     ", &s->u.rect.y1, 0, HEIGHT - 1);
            get_input_int("  New Bottom-Right X (0-49): ", &s->u.rect.x2, 0, WIDTH - 1);
            get_input_int("  New Bottom-Right Y (0-19): ", &s->u.rect.y2, 0, HEIGHT - 1);
            break;
        case SHAPE_CIRCLE:
            printf("Current: Center (%d, %d), Radius %d\n",
                   s->u.circle.cx, s->u.circle.cy, s->u.circle.r);
            get_input_int("  New Center X (0-49): ", &s->u.circle.cx, 0, WIDTH - 1);
            get_input_int("  New Center Y (0-19): ", &s->u.circle.cy, 0, HEIGHT - 1);
            get_input_int("  New Radius (1-50):   ", &s->u.circle.r, 1, 50);
            break;
        case SHAPE_TRIANGLE:
            printf("Current: (%d, %d), (%d, %d), (%d, %d)\n",
                   s->u.triangle.x1, s->u.triangle.y1,
                   s->u.triangle.x2, s->u.triangle.y2,
                   s->u.triangle.x3, s->u.triangle.y3);
            get_input_int("  New Vertex 1 X (0-49): ", &s->u.triangle.x1, 0, WIDTH - 1);
            get_input_int("  New Vertex 1 Y (0-19): ", &s->u.triangle.y1, 0, HEIGHT - 1);
            get_input_int("  New Vertex 2 X (0-49): ", &s->u.triangle.x2, 0, WIDTH - 1);
            get_input_int("  New Vertex 2 Y (0-19): ", &s->u.triangle.y2, 0, HEIGHT - 1);
            get_input_int("  New Vertex 3 X (0-49): ", &s->u.triangle.x3, 0, WIDTH - 1);
            get_input_int("  New Vertex 3 Y (0-19): ", &s->u.triangle.y3, 0, HEIGHT - 1);
            break;
    }

    printf("\nShape %d modified successfully!\n", target_id);
    render_all();
}

int main() {
    clear_canvas();
    printf("===========================================\n");
    printf("        Welcome to the 2D Graphics Editor  \n");
    printf("===========================================\n");

    int choice;
    while (1) {
        render_all();
        display_canvas();

        printf("--- Main Menu ---\n");
        printf("1. Add a Shape\n");
        printf("2. Delete a Shape\n");
        printf("3. Modify a Shape\n");
        printf("4. Display Canvas\n");
        printf("5. List Active Shapes\n");
        printf("6. Exit\n");

        if (!get_input_int("Enter option (1-6): ", &choice, 1, 6)) {
            printf("EOF detected. Exiting...\n");
            break;
        }

        if (choice == 6) {
            printf("Thank you for using the 2D Graphics Editor!\n");
            break;
        }

        switch (choice) {
            case 1:
                add_shape_menu();
                break;
            case 2:
                delete_shape_menu();
                break;
            case 3:
                modify_shape_menu();
                break;
            case 4:
                // Canvas is automatically displayed at start of loop
                break;
            case 5:
                print_shapes_list();
                break;
        }
    }

    return 0;
}
