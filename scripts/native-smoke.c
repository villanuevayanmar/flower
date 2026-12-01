#include <stdio.h>
#include <math.h>
#include "../src/sunflower.c"

int main(void) {
    build_scene();
    if (point_count < 20000 || line_count < 1000 || line_count % 2 != 0) return 1;
    for (int i = 0; i < point_count; ++i) {
        const float values[] = { points[i].x, points[i].y, points[i].z,
                                 points[i].r, points[i].g, points[i].b,
                                 points[i].size, points[i].seed };
        for (int k = 0; k < 8; ++k) if (!isfinite(values[k])) return 2;
    }
    for (int i = 0; i < line_count; ++i) {
        const float values[] = { lines[i].x, lines[i].y, lines[i].z,
                                 lines[i].r, lines[i].g, lines[i].b,
                                 lines[i].size, lines[i].seed };
        for (int k = 0; k < 8; ++k) if (!isfinite(values[k])) return 3;
    }
    printf("Native C smoke test passed: %d point vertices, %d line vertices.\n",
           point_count, line_count);
    return 0;
}
