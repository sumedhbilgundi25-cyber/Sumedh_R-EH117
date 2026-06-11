#include <stdio.h>
#include <string.h>
#include "graphics_editor.h"

// Fills the 2D canvas with the background character '_'
void init_canvas(char canvas[ROWS][COLS]) {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            canvas[r][c] = '_';
        }
    }
}

// Clears the canvas and draws all currently active shapes onto it
void redraw_canvas(char canvas[ROWS][COLS], ShapeObject shapes[], int shape_count) {
    init_canvas(canvas);
    for (int i = 0; i < shape_count; i++) {
        if (shapes[i].active) {
            switch (shapes[i].type) {
                case SHAPE_LINE:
                    draw_line(canvas, 
                              shapes[i].params.line.x1, shapes[i].params.line.y1, 
                              shapes[i].params.line.x2, shapes[i].params.line.y2);
                    break;
                case SHAPE_RECTANGLE:
                    draw_rectangle(canvas, 
                                   shapes[i].params.rect.x, shapes[i].params.rect.y, 
                                   shapes[i].params.rect.width, shapes[i].params.rect.height);
                    break;
                case SHAPE_CIRCLE:
                    draw_circle(canvas, 
                                shapes[i].params.circle.cx, shapes[i].params.circle.cy, 
                                shapes[i].params.circle.radius);
                    break;
                case SHAPE_TRIANGLE:
                    draw_triangle(canvas, 
                                  shapes[i].params.triangle.x1, shapes[i].params.triangle.y1, 
                                  shapes[i].params.triangle.x2, shapes[i].params.triangle.y2, 
                                  shapes[i].params.triangle.x3, shapes[i].params.triangle.y3);
                    break;
            }
        }
    }
}

// Displays the canvas on the terminal with coordinates printed as surrounding headers
void display_canvas(char canvas[ROWS][COLS]) {
    // Print column header (tens digit)
    printf("    ");
    for (int c = 0; c < COLS; c++) {
        if (c % 10 == 0) {
            printf("%d", c / 10);
        } else {
            printf(" ");
        }
    }
    printf("\n");

    // Print column header (ones digit)
    printf("    ");
    for (int c = 0; c < COLS; c++) {
        printf("%d", c % 10);
    }
    printf("\n");

    // Print top border
    printf("   +");
    for (int c = 0; c < COLS; c++) printf("-");
    printf("+\n");

    // Print canvas rows
    for (int r = 0; r < ROWS; r++) {
        printf("%02d |", r);
        for (int c = 0; c < COLS; c++) {
            printf("%c", canvas[r][c]);
        }
        printf("|\n");
    }

    // Print bottom border
    printf("   +");
    for (int c = 0; c < COLS; c++) printf("-");
    printf("+\n");
}

// Prints formatting descriptions of shape objects
void print_shape_details(const ShapeObject *shape) {
    if (!shape || !shape->active) return;

    printf("[ID: %d] ", shape->id);
    switch (shape->type) {
        case SHAPE_LINE:
            printf("Line from (%d, %d) to (%d, %d)\n", 
                   shape->params.line.x1, shape->params.line.y1, 
                   shape->params.line.x2, shape->params.line.y2);
            break;
        case SHAPE_RECTANGLE:
            printf("Rectangle at top-left (%d, %d), width = %d, height = %d\n", 
                   shape->params.rect.x, shape->params.rect.y, 
                   shape->params.rect.width, shape->params.rect.height);
            break;
        case SHAPE_CIRCLE:
            printf("Circle at center (%d, %d), radius = %d\n", 
                   shape->params.circle.cx, shape->params.circle.cy, 
                   shape->params.circle.radius);
            break;
        case SHAPE_TRIANGLE:
            printf("Triangle with vertices (%d, %d), (%d, %d), (%d, %d)\n", 
                   shape->params.triangle.x1, shape->params.triangle.y1, 
                   shape->params.triangle.x2, shape->params.triangle.y2, 
                   shape->params.triangle.x3, shape->params.triangle.y3);
            break;
    }
}

// Lists all active shapes
void list_shapes(const ShapeObject shapes[], int shape_count) {
    int active_found = 0;
    for (int i = 0; i < shape_count; i++) {
        if (shapes[i].active) {
            print_shape_details(&shapes[i]);
            active_found = 1;
        }
    }
    if (!active_found) {
        printf("(No active shapes in the picture)\n");
    }
}

// Flushes remnants out of stdin to prevent input consumption errors
void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Safely requests an integer from console and checks bound limits
int read_int(const char *prompt, int min_val, int max_val) {
    int val;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &val) == 1) {
            if (val >= min_val && val <= max_val) {
                clear_input_buffer();
                return val;
            } else {
                printf("Error: Input must be between %d and %d.\n", min_val, max_val);
            }
        } else {
            printf("Error: Invalid integer input.\n");
        }
        clear_input_buffer();
    }
}
