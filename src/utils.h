#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>

#include "point.h"
#include "vector.h"
#include "ray.h"
#include "image.h"
#include "sphere.h"
#include "color.h"

static inline Ray get_ray_between_two_points(Point from_point, Point to_point) {
    Vector direction_vector = { .x = to_point.x-from_point.x, .y = to_point.y-from_point.y, .z = to_point.z-from_point.z };
    Ray ray = {.origin_point = from_point, .direction_vector = direction_vector };
    return ray;
}

static inline Point get_point_by_adding_vector(Point from_point, Vector vector) {
    return (Point) {.x = from_point.x+vector.x, .y = from_point.y+vector.y, .z = from_point.z+vector.z};
}

Color_f get_ray_color(const Ray ray, const double scalar);

#endif
