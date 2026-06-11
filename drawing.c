#include <stdlib.h>
#include "graphics_editor.h"

// Bresenham's Line Algorithm
// Plots a line from (x1, y1) to (x2, y2)
void draw_line(char canvas[ROWS][COLS], int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    while (1) {
        // Bounds check before drawing a pixel
        if (x1 >= 0 && x1 < COLS && y1 >= 0 && y1 < ROWS) {
            canvas[y1][x1] = '*';
        }

        if (x1 == x2 && y1 == y2) {
            break;
        }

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

// Draws a rectangle boundary using the top-left corner, width, and height.
// Utilizes draw_line to handle out-of-bounds clipping gracefully.
void draw_rectangle(char canvas[ROWS][COLS], int x, int y, int w, int h) {
    if (w <= 0 || h <= 0) return;

    int x_end = x + w - 1;
    int y_end = y + h - 1;

    // Top edge
    draw_line(canvas, x, y, x_end, y);
    // Bottom edge
    draw_line(canvas, x, y_end, x_end, y_end);
    // Left edge
    draw_line(canvas, x, y, x, y_end);
    // Right edge
    draw_line(canvas, x_end, y, x_end, y_end);
}

// Helper function to plot symmetric points of a circle
static void plot_circle_points(char canvas[ROWS][COLS], int cx, int cy, int x, int y) {
    int px[] = {cx + x, cx - x, cx + x, cx - x, cx + y, cx - y, cx + y, cx - y};
    int py[] = {cy + y, cy + y, cy - y, cy - y, cy + x, cy + x, cy - x, cy - x};

    for (int i = 0; i < 8; i++) {
        if (px[i] >= 0 && px[i] < COLS && py[i] >= 0 && py[i] < ROWS) {
            canvas[py[i]][px[i]] = '*';
        }
    }
}

// Midpoint Circle Algorithm (Bresenham's Circle)
// Plots a circle with center (cx, cy) and radius r
void draw_circle(char canvas[ROWS][COLS], int cx, int cy, int r) {
    if (r < 0) return;
    if (r == 0) {
        if (cx >= 0 && cx < COLS && cy >= 0 && cy < ROWS) {
            canvas[cy][cx] = '*';
        }
        return;
    }

    int x = 0;
    int y = r;
    int d = 3 - 2 * r;

    plot_circle_points(canvas, cx, cy, x, y);

    while (y >= x) {
        x++;
        if (d > 0) {
            y--;
            d = d + 4 * (x - y) + 10;
        } else {
            d = d + 4 * x + 6;
        }
        plot_circle_points(canvas, cx, cy, x, y);
    }
}

// Draws a triangle by connecting three vertices with lines
void draw_triangle(char canvas[ROWS][COLS], int x1, int y1, int x2, int y2, int x3, int y3) {
    draw_line(canvas, x1, y1, x2, y2);
    draw_line(canvas, x2, y2, x3, y3);
    draw_line(canvas, x3, y3, x1, y1);
}
