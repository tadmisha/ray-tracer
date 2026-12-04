#ifndef POINT_H
#define POINT_H

#include <math.h>

typedef struct Point {
    double x;
    double y;
    double z;
} Point;

static inline double get_distance_between_two_points(const Point point1, const Point point2) {
    return sqrt((point1.x-point2.x)*(point1.x-point2.x)+
                (point1.y-point2.y)*(point1.y-point2.y)+
                (point1.z-point2.z)*(point1.z-point2.z));
}

#endif