#ifndef RAY_H
#define RAY_H

#include "vector.h"
#include "point.h"
#include "color.h"

typedef struct Ray { //? A ray that starts at origin point, points at direction of the given vector
    struct Point origin_point;
    struct Vector direction_vector;
} Ray;

static inline Ray ray_multiplied_by_constant(Ray ray, double k) {
    return (Ray) { .origin_point = ray.origin_point,
                   .direction_vector.x = ray.direction_vector.x*k, 
                   .direction_vector.y = ray.direction_vector.y*k, 
                   .direction_vector.z = ray.direction_vector.z*k };
}


#endif