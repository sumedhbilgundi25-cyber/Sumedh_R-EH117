#ifndef GRAPHICS_EDITOR_H
#define GRAPHICS_EDITOR_H

#define ROWS 25
#define COLS 80
#define MAX_SHAPES 100

// Shape types
typedef enum {
    SHAPE_LINE,
    SHAPE_RECTANGLE,
    SHAPE_CIRCLE,
    SHAPE_TRIANGLE
} ShapeType;

// Shape parameters
typedef struct {
    int x1, y1;
    int x2, y2;
} LineParams;

typedef struct {
    int x, y;
    int width, height;
} RectParams;

typedef struct {
    int cx, cy;
    int radius;
} CircleParams;

typedef struct {
    int x1, y1;
    int x2, y2;
    int x3, y3;
} TriangleParams;

// Unified shape representation
typedef struct {
    int id;
    ShapeType type;
    union {
        LineParams line;
        RectParams rect;
        CircleParams circle;
        TriangleParams triangle;
    } params;
    int active; // 1 if active, 0 if deleted
} ShapeObject;

// Low-level drawing functions (drawing.c)
void draw_line(char canvas[ROWS][COLS], int x1, int y1, int x2, int y2);
void draw_rectangle(char canvas[ROWS][COLS], int x, int y, int w, int h);
void draw_circle(char canvas[ROWS][COLS], int cx, int cy, int r);
void draw_triangle(char canvas[ROWS][COLS], int x1, int y1, int x2, int y2, int x3, int y3);

// Canvas and Shape management functions (editor.c)
void init_canvas(char canvas[ROWS][COLS]);
void redraw_canvas(char canvas[ROWS][COLS], ShapeObject shapes[], int shape_count);
void display_canvas(char canvas[ROWS][COLS]);
void print_shape_details(const ShapeObject *shape);
void list_shapes(const ShapeObject shapes[], int shape_count);

// Input and Utility functions (editor.c)
void clear_input_buffer(void);
int read_int(const char *prompt, int min_val, int max_val);

#endif // GRAPHICS_EDITOR_H
