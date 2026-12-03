#ifndef COLOR_H
#define COLOR_H

#include <stdint.h>

typedef struct Color_f { //? Color as floating point numbers for precision in ray tracing calculations
    double red;
    double green;
    double blue;
} Color_f;

typedef struct Color_i { //? Color as 0-255 ints for optimization
    uint8_t red;
    uint8_t green;
    uint8_t blue;
} Color_i;

static inline Color_i color_f_to_i(const Color_f color_f) { //! Placeholder
    Color_i color_i = {.red = color_f.red > 1 ? 255 : (double) color_f.red*255,
                       .green = color_f.green > 1 ? 255 : (double) color_f.green*255,
                       .blue = color_f.blue > 1 ? 255 : (double) color_f.blue*255};
    return color_i;
}

#endif