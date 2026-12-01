/* Procedural sunflower geometry. Compiled to WebAssembly for the browser. */

typedef struct {
    float x, y, z;
    float r, g, b;
    float size, seed;
} Vertex;

#define MAX_POINTS 60000
#define MAX_LINES  24000
#define PI 3.14159265358979323846f
#define TAU 6.28318530717958647692f

static Vertex points[MAX_POINTS];
static Vertex lines[MAX_LINES];
static int point_count = 0;
static int line_count = 0;
static unsigned int random_state = 0x51A7F10u;

static float absf(float x) { return x < 0.0f ? -x : x; }
static float clampf(float x, float a, float b) { return x < a ? a : (x > b ? b : x); }
static float mixf(float a, float b, float t) { return a + (b - a) * t; }

static float random01(void) {
    random_state ^= random_state << 13;
    random_state ^= random_state >> 17;
    random_state ^= random_state << 5;
    return (float)(random_state & 0x00FFFFFFu) / 16777216.0f;
}

static float random_range(float a, float b) {
    return a + (b - a) * random01();
}

static float sqrt_approx(float x) {
    if (x <= 0.0f) return 0.0f;
    float guess = x > 1.0f ? x : 1.0f;
    for (int i = 0; i < 7; ++i) guess = 0.5f * (guess + x / guess);
    return guess;
}

static float sin_approx(float x) {
    while (x > PI) x -= TAU;
    while (x < -PI) x += TAU;
    float x2 = x * x;
    return x * (1.0f - x2 * (1.0f / 6.0f) + x2 * x2 * (1.0f / 120.0f)
                - x2 * x2 * x2 * (1.0f / 5040.0f));
}

static float cos_approx(float x) {
    return sin_approx(x + PI * 0.5f);
}

static void push_vertex(Vertex *buffer, int *count, int limit,
                        float x, float y, float z,
                        float r, float g, float b,
                        float size, float seed) {
    if (*count >= limit) return;
    Vertex *v = &buffer[(*count)++];
    v->x = x; v->y = y; v->z = z;
    v->r = r; v->g = g; v->b = b;
    v->size = size; v->seed = seed;
}

static void point(float x, float y, float z,
                  float r, float g, float b, float size) {
    push_vertex(points, &point_count, MAX_POINTS,
                x, y, z, r, g, b, size, random01());
}

static void line_vertex(float x, float y, float z,
                        float r, float g, float b, float alpha) {
    push_vertex(lines, &line_count, MAX_LINES,
                x, y, z, r, g, b, alpha, random01());
}

static void add_line(float ax, float ay, float az,
                     float bx, float by, float bz,
                     float r, float g, float b, float alpha) {
    line_vertex(ax, ay, az, r, g, b, alpha);
    line_vertex(bx, by, bz, r, g, b, alpha);
}

static void add_petal(float cx, float cy, float cz,
                      float angle, float length, float width,
                      float variation, int samples) {
    float ca = cos_approx(angle);
    float sa = sin_approx(angle);

    for (int i = 0; i < samples; ++i) {
        float u = 0.025f + random01() * 0.95f;
        float v = random_range(-1.0f, 1.0f);
        float s = sin_approx(PI * u);
        float w = width * s * sqrt_approx(s);
        float radial = 0.34f + u * length;
        float across = v * w;

        float x = cx + ca * radial - sa * across;
        float y = cy + sa * radial + ca * across;
        float z = cz + 0.035f + 0.10f * s - 0.035f * v * v
                  + 0.018f * sin_approx(u * 16.0f + variation) * v;

        float base_t = clampf(u * 1.2f, 0.0f, 1.0f);
        float edge_t = absf(v);
        float r = mixf(0.98f, 1.0f, base_t);
        float g = mixf(0.53f, 0.86f, base_t);
        float b = mixf(0.08f, 0.30f, base_t);
        float tip = clampf((u - 0.72f) * 2.8f, 0.0f, 0.78f);
        r = mixf(r, 1.0f, tip);
        g = mixf(g, 0.97f, tip);
        b = mixf(b, 0.67f, tip);
        float edge = clampf((edge_t - 0.78f) * 1.5f, 0.0f, 0.30f);
        r = mixf(r, 1.0f, edge);
        g = mixf(g, 0.94f, edge);
        b = mixf(b, 0.58f, edge);
        float shade = random_range(0.88f, 1.08f) * (0.94f + 0.06f * s);
        point(x, y, z, r * shade, g * shade, b * shade,
              random_range(1.25f, 2.35f));
    }

    /* Fine veins follow the petal surface; each pair is one WebGL line. */
    for (int vein = -1; vein <= 1; ++vein) {
        float side = (float)vein * 0.56f;
        float px = 0.0f, py = 0.0f, pz = 0.0f;
        for (int step = 0; step <= 12; ++step) {
            float u = (float)step / 12.0f;
            float s = sin_approx(PI * u);
            float radial = 0.34f + u * length;
            float across = side * width * s * sqrt_approx(s);
            float x = cx + ca * radial - sa * across;
            float y = cy + sa * radial + ca * across;
            float z = cz + 0.035f + 0.10f * s - 0.035f * side * side
                      + 0.003f;
            if (step > 0) {
                add_line(px, py, pz, x, y, z,
                         1.0f, 0.78f, 0.29f, vein == 0 ? 0.19f : 0.09f);
            }
            px = x; py = y; pz = z;
        }
    }
}

static void add_disk(float cx, float cy, float cz) {
    const int seeds = 9800;
    const float golden_angle = 2.39996323f;
    for (int i = 0; i < seeds; ++i) {
        float t = ((float)i + 0.5f) / (float)seeds;
        float radius = 0.405f * sqrt_approx(t);
        float angle = (float)i * golden_angle;
        float x = cx + cos_approx(angle) * radius + random_range(-0.004f, 0.004f);
        float y = cy + sin_approx(angle) * radius + random_range(-0.004f, 0.004f);
        float z = cz + 0.135f + 0.045f * (1.0f - t) + random_range(-0.008f, 0.008f);

        float pick = random01();
        float r, g, b;
        if (pick < 0.56f) { r = 0.27f; g = 0.105f; b = 0.035f; }
        else if (pick < 0.83f) { r = 0.48f; g = 0.22f; b = 0.055f; }
        else { r = 0.76f; g = 0.43f; b = 0.10f; }
        float shade = random_range(0.78f, 1.20f);
        point(x, y, z, r * shade, g * shade, b * shade,
              random_range(1.35f, 2.55f));
    }

    /* A restrained amber ring separates the disk from the petals. */
    for (int i = 0; i < 260; ++i) {
        float a = TAU * (float)i / 260.0f;
        float r = 0.412f + random_range(-0.008f, 0.008f);
        point(cx + cos_approx(a) * r,
              cy + sin_approx(a) * r,
              cz + 0.13f,
              1.0f, 0.66f, 0.15f, random_range(1.4f, 2.2f));
    }
}

static void add_stem(void) {
    const float ax = 0.22f, ay = 1.05f;
    const float bx = -0.14f, by = -1.58f;
    const float cx = -0.10f, cy = -0.15f;
    for (int i = 0; i < 5200; ++i) {
        float t = random01();
        float m = 1.0f - t;
        float x = m * m * ax + 2.0f * m * t * cx + t * t * bx;
        float y = m * m * ay + 2.0f * m * t * cy + t * t * by;
        float a = random_range(0.0f, TAU);
        float radius = random_range(0.022f, 0.043f);
        float z = sin_approx(a) * radius;
        x += cos_approx(a) * radius;
        float light = random_range(0.78f, 1.13f);
        point(x, y, z, 0.18f * light, 0.39f * light, 0.085f * light,
              random_range(1.15f, 1.9f));
    }
}

static void add_leaf(float bx, float by, float angle, float length, float width) {
    float ca = cos_approx(angle);
    float sa = sin_approx(angle);

    for (int i = 0; i < 1900; ++i) {
        float u = 0.02f + random01() * 0.96f;
        float v = random_range(-1.0f, 1.0f);
        float s = sin_approx(PI * u);
        float w = width * s * sqrt_approx(s);
        float along = u * length;
        float across = v * w;
        float x = bx + ca * along - sa * across;
        float y = by + sa * along + ca * across;
        float z = 0.02f + 0.06f * s + 0.018f * (1.0f - v * v);
        float shade = random_range(0.82f, 1.16f);
        float vein = clampf(0.24f + u * 0.28f + (1.0f - absf(v)) * 0.22f, 0.0f, 0.85f);
        point(x, y, z,
              mixf(0.07f, 0.36f, vein) * shade,
              mixf(0.23f, 0.58f, vein) * shade,
              mixf(0.035f, 0.13f, vein) * shade,
              random_range(1.15f, 1.9f));
    }

    /* Main leaf vein. */
    for (int i = 0; i < 17; ++i) {
        float u0 = (float)i / 17.0f;
        float u1 = (float)(i + 1) / 17.0f;
        float x0 = bx + ca * (u0 * length);
        float y0 = by + sa * (u0 * length);
        float x1 = bx + ca * (u1 * length);
        float y1 = by + sa * (u1 * length);
        add_line(x0, y0, 0.10f, x1, y1, 0.10f,
                 0.55f, 0.72f, 0.29f, 0.36f);
    }

    /* Short side veins. */
    for (int side = -1; side <= 1; side += 2) {
        for (int i = 2; i < 10; ++i) {
            float u = (float)i / 11.0f;
            float s = sin_approx(PI * u);
            float tip_u = u + 0.12f;
            float x0 = bx + ca * (u * length);
            float y0 = by + sa * (u * length);
            float x1 = bx + ca * (tip_u * length) - sa * (side * width * s * 0.66f);
            float y1 = by + sa * (tip_u * length) + ca * (side * width * s * 0.66f);
            add_line(x0, y0, 0.105f, x1, y1, 0.07f,
                     0.35f, 0.56f, 0.20f, 0.17f);
        }
    }
}

static void add_pollen(void) {
    for (int i = 0; i < 520; ++i) {
        float a = random_range(0.0f, TAU);
        float radius = random_range(0.88f, 1.48f);
        float y_bias = random_range(-0.25f, 0.75f);
        float x = 0.22f + cos_approx(a) * radius;
        float y = 1.10f + sin_approx(a) * radius * 0.82f + y_bias;
        float z = random_range(-0.34f, 0.46f);
        float brightness = random_range(0.62f, 1.0f);
        point(x, y, z, 1.0f, 0.68f * brightness, 0.20f * brightness,
              random_range(1.2f, 2.8f));
    }
}

__attribute__((visibility("default"))) void build_scene(void) {
    point_count = 0;
    line_count = 0;
    random_state = 0x51A7F10u;

    const float cx = 0.22f;
    const float cy = 1.10f;
    const float cz = 0.0f;

    /* Outer ray florets. */
    for (int i = 0; i < 28; ++i) {
        float angle = TAU * (float)i / 28.0f + 0.035f * sin_approx((float)i * 2.1f);
        float length = random_range(0.90f, 1.06f);
        float width = random_range(0.105f, 0.135f);
        add_petal(cx, cy, cz, angle, length, width, random_range(0.0f, TAU), 620);
    }

    /* A shorter inner ring gives the bloom more depth. */
    for (int i = 0; i < 14; ++i) {
        float angle = TAU * ((float)i + 0.5f) / 14.0f;
        add_petal(cx, cy, cz + 0.025f, angle, 0.78f,
                  0.105f, random_range(0.0f, TAU), 360);
    }

    add_disk(cx, cy, cz);
    add_stem();
    add_leaf(0.08f, 0.18f, 2.62f, 0.93f, 0.25f);
    add_leaf(-0.03f, -0.72f, 0.62f, 0.82f, 0.23f);
    add_pollen();
}

__attribute__((visibility("default"))) int get_points_ptr(void) {
    return (int)(unsigned long)points;
}

__attribute__((visibility("default"))) int get_points_count(void) {
    return point_count;
}

__attribute__((visibility("default"))) int get_lines_ptr(void) {
    return (int)(unsigned long)lines;
}

__attribute__((visibility("default"))) int get_lines_count(void) {
    return line_count;
}