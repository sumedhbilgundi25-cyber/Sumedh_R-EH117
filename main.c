#include <stdio.h>
#include <stdlib.h>
#include "graphics_editor.h"

static int next_id = 1;
static ShapeObject shapes[MAX_SHAPES];
static int shape_count = 0;
static char canvas[ROWS][COLS];

// Helper to search for an active shape by ID
static int find_shape_by_id(int id) {
    for (int i = 0; i < shape_count; i++) {
        if (shapes[i].id == id && shapes[i].active) {
            return i;
        }
    }
    return -1;
}

// Prompts user for parameters to add a new shape
static void prompt_add_shape(void) {
    if (shape_count >= MAX_SHAPES) {
        printf("Error: Canvas capacity reached. Cannot add more shapes.\n");
        return;
    }

    printf("\n--- Add a New Shape ---\n");
    printf("1. Line\n");
    printf("2. Rectangle\n");
    printf("3. Circle\n");
    printf("4. Triangle\n");
    printf("5. Back to Main Menu\n");
    int choice = read_int("Select shape type (1-5): ", 1, 5);

    if (choice == 5) return;

    ShapeObject new_shape;
    new_shape.id = next_id++;
    new_shape.active = 1;

    switch (choice) {
        case 1: // Line
            new_shape.type = SHAPE_LINE;
            printf("\nEnter Line parameters:\n");
            new_shape.params.line.x1 = read_int("  x1 (0-79): ", 0, COLS - 1);
            new_shape.params.line.y1 = read_int("  y1 (0-24): ", 0, ROWS - 1);
            new_shape.params.line.x2 = read_int("  x2 (0-79): ", 0, COLS - 1);
            new_shape.params.line.y2 = read_int("  y2 (0-24): ", 0, ROWS - 1);
            break;

        case 2: // Rectangle
            new_shape.type = SHAPE_RECTANGLE;
            printf("\nEnter Rectangle parameters:\n");
            new_shape.params.rect.x = read_int("  Top-left x (0-79): ", 0, COLS - 1);
            new_shape.params.rect.y = read_int("  Top-left y (0-24): ", 0, ROWS - 1);
            new_shape.params.rect.width = read_int("  Width (1-80): ", 1, COLS);
            new_shape.params.rect.height = read_int("  Height (1-25): ", 1, ROWS);
            break;

        case 3: // Circle
            new_shape.type = SHAPE_CIRCLE;
            printf("\nEnter Circle parameters:\n");
            new_shape.params.circle.cx = read_int("  Center x (0-79): ", 0, COLS - 1);
            new_shape.params.circle.cy = read_int("  Center y (0-24): ", 0, ROWS - 1);
            new_shape.params.circle.radius = read_int("  Radius (0-40): ", 0, 40);
            break;

        case 4: // Triangle
            new_shape.type = SHAPE_TRIANGLE;
            printf("\nEnter Triangle parameters:\n");
            new_shape.params.triangle.x1 = read_int("  x1 (0-79): ", 0, COLS - 1);
            new_shape.params.triangle.y1 = read_int("  y1 (0-24): ", 0, ROWS - 1);
            new_shape.params.triangle.x2 = read_int("  x2 (0-79): ", 0, COLS - 1);
            new_shape.params.triangle.y2 = read_int("  y2 (0-24): ", 0, ROWS - 1);
            new_shape.params.triangle.x3 = read_int("  x3 (0-79): ", 0, COLS - 1);
            new_shape.params.triangle.y3 = read_int("  y3 (0-24): ", 0, ROWS - 1);
            break;
    }

    shapes[shape_count++] = new_shape;
    redraw_canvas(canvas, shapes, shape_count);
    printf("\nShape added successfully!\n");
}

// Prompts user to select a shape by ID to delete it
static void prompt_delete_shape(void) {
    printf("\n--- Delete a Shape ---\n");
    list_shapes(shapes, shape_count);
    
    // Check if there are active shapes
    int active_exists = 0;
    for (int i = 0; i < shape_count; i++) {
        if (shapes[i].active) {
            active_exists = 1;
            break;
        }
    }
    if (!active_exists) return;

    int id = read_int("\nEnter the ID of the shape to delete (or 0 to cancel): ", 0, next_id - 1);
    if (id == 0) return;

    int index = find_shape_by_id(id);
    if (index == -1) {
        printf("Error: Shape ID %d not found or already deleted.\n", id);
        return;
    }

    shapes[index].active = 0;
    redraw_canvas(canvas, shapes, shape_count);
    printf("Shape %d deleted successfully!\n", id);
}

// Prompts user to select a shape by ID and input new parameters for it
static void prompt_modify_shape(void) {
    printf("\n--- Modify a Shape ---\n");
    list_shapes(shapes, shape_count);

    // Check if there are active shapes
    int active_exists = 0;
    for (int i = 0; i < shape_count; i++) {
        if (shapes[i].active) {
            active_exists = 1;
            break;
        }
    }
    if (!active_exists) return;

    int id = read_int("\nEnter the ID of the shape to modify (or 0 to cancel): ", 0, next_id - 1);
    if (id == 0) return;

    int index = find_shape_by_id(id);
    if (index == -1) {
        printf("Error: Shape ID %d not found or is deleted.\n", id);
        return;
    }

    printf("\nModifying shape details:\n");
    print_shape_details(&shapes[index]);

    switch (shapes[index].type) {
        case SHAPE_LINE:
            printf("\nEnter new parameters for the Line:\n");
            shapes[index].params.line.x1 = read_int("  x1 (0-79): ", 0, COLS - 1);
            shapes[index].params.line.y1 = read_int("  y1 (0-24): ", 0, ROWS - 1);
            shapes[index].params.line.x2 = read_int("  x2 (0-79): ", 0, COLS - 1);
            shapes[index].params.line.y2 = read_int("  y2 (0-24): ", 0, ROWS - 1);
            break;

        case SHAPE_RECTANGLE:
            printf("\nEnter new parameters for the Rectangle:\n");
            shapes[index].params.rect.x = read_int("  Top-left x (0-79): ", 0, COLS - 1);
            shapes[index].params.rect.y = read_int("  Top-left y (0-24): ", 0, ROWS - 1);
            shapes[index].params.rect.width = read_int("  Width (1-80): ", 1, COLS);
            shapes[index].params.rect.height = read_int("  Height (1-25): ", 1, ROWS);
            break;

        case SHAPE_CIRCLE:
            printf("\nEnter new parameters for the Circle:\n");
            shapes[index].params.circle.cx = read_int("  Center x (0-79): ", 0, COLS - 1);
            shapes[index].params.circle.cy = read_int("  Center y (0-24): ", 0, ROWS - 1);
            shapes[index].params.circle.radius = read_int("  Radius (0-40): ", 0, 40);
            break;

        case SHAPE_TRIANGLE:
            printf("\nEnter new parameters for the Triangle:\n");
            shapes[index].params.triangle.x1 = read_int("  x1 (0-79): ", 0, COLS - 1);
            shapes[index].params.triangle.y1 = read_int("  y1 (0-24): ", 0, ROWS - 1);
            shapes[index].params.triangle.x2 = read_int("  x2 (0-79): ", 0, COLS - 1);
            shapes[index].params.triangle.y2 = read_int("  y2 (0-24): ", 0, ROWS - 1);
            shapes[index].params.triangle.x3 = read_int("  x3 (0-79): ", 0, COLS - 1);
            shapes[index].params.triangle.y3 = read_int("  y3 (0-24): ", 0, ROWS - 1);
            break;
    }

    redraw_canvas(canvas, shapes, shape_count);
    printf("Shape %d modified successfully!\n", id);
}

int main(void) {
    init_canvas(canvas);

    printf("===========================================\n");
    printf("      WELCOME TO 2D GRAPHICS EDITOR        \n");
    printf("===========================================\n");
    printf("Canvas size: %dx%d (X: 0-%d, Y: 0-%d)\n", COLS, ROWS, COLS-1, ROWS-1);
    printf("Background character: '_'\n");
    printf("Drawing character: '*'\n");

    while (1) {
        printf("\n");
        display_canvas(canvas);
        
        printf("\nActive Shapes:\n");
        list_shapes(shapes, shape_count);

        printf("\n--- MENU ---\n");
        printf("1. Add a Shape\n");
        printf("2. Delete a Shape\n");
        printf("3. Modify a Shape\n");
        printf("4. Redraw/Display Canvas\n");
        printf("5. Exit\n");

        int choice = read_int("Enter your choice (1-5): ", 1, 5);
        if (choice == 5) {
            printf("\nExiting Graphics Editor. Goodbye!\n");
            break;
        }

        switch (choice) {
            case 1:
                prompt_add_shape();
                break;
            case 2:
                prompt_delete_shape();
                break;
            case 3:
                prompt_modify_shape();
                break;
            case 4:
                redraw_canvas(canvas, shapes, shape_count);
                printf("\nCanvas redrawn.\n");
                break;
        }
    }

    return 0;
}
