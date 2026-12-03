#ifndef RAY_H
#define RAY_H

#include "vector.h"
#include "point.h"

typedef struct Ray { //? A ray that starts at origin point, points at direction of the given vector
    struct Point origin_point;
    struct Vector direction_vector;
} Ray;

#endif