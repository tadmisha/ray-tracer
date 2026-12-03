#ifndef VIEWPORT_H
#define VIEWPORT_H
#include "point.h"
#include "vector.h"

typedef struct Viewport_Step {
    struct Vector horizontal;
    struct Vector vertical;
} Viewport_Step;

typedef struct Viewport_Dimensions {
    double width;
    double height;
} Viewport_Dimensions;

typedef struct Viewport {
    struct Point lefttop_point;
    struct Viewport_Dimensions dimensions;
    struct Viewport_Step step;
} Viewport;


static inline double viewport_get_width(double height, unsigned int pixel_width, unsigned int pixel_height) { return height*((double) pixel_width/pixel_height); }

#endif