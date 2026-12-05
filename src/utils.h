#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>

#include "data_structures.h"


static inline Point get_point_by_adding_vector(Point from_point, Vector vector) {
    return (Point) {.x = from_point.x+vector.x, .y = from_point.y+vector.y, .z = from_point.z+vector.z};
}

static inline Vector vector_between_two_points(Point point1, Point point2) {
    return (Vector) { .x = point2.x-point1.x, .y = point2.y-point1.y, .z = point2.z-point1.z };
}

static inline Ray get_ray_between_two_points(Point from_point, Point to_point) {
    Vector direction_vector = vector_between_two_points(from_point, to_point);
    Ray ray = {.origin_point = from_point, .direction_vector = direction_vector };
    return ray;
}

static inline Point point_from_ray(const Ray ray) {
    return get_point_by_adding_vector(ray.origin_point, ray.direction_vector);
}

Color_f get_ray_color(const Vector normal_vector);

#endif
