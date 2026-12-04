#ifndef VECTOR_H
#define VECTOR_H

#include <math.h>

typedef struct Vector {
    double x;
    double y;
    double z;
} Vector;


static inline double vector_get_length(Vector vector) {
    return sqrt(vector.x*vector.x+vector.y*vector.y+vector.z*vector.z);
}

static inline Vector vector_to_unit_vector(Vector vector) {
    double k = 1.0 / vector_get_length(vector);
    Vector unit_vector = {.x = vector.x*k, .y = vector.y*k, .z = vector.z*k};
    return unit_vector;
}

#endif