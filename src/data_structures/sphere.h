#ifndef SPHERE_H
#define SPHERE_H

#include <math.h>
#include <stdio.h>

#include "point.h"
#include "ray.h"

typedef struct Sphere {
    Point center;
    double radius;
} Sphere;


static inline double sphere_and_ray_intersection_scalar(const Sphere sphere, const Ray ray) {
    double i = ray.direction_vector.x;
    double j = ray.direction_vector.y;
    double k = ray.direction_vector.z;
    
    double x_a = ray.origin_point.x;
    double y_a = ray.origin_point.y;
    double z_a = ray.origin_point.z;

    double x_b = sphere.center.x;
    double y_b = sphere.center.y;
    double z_b = sphere.center.z;
    double r = sphere.radius;

    double a = i*i+j*j+k*k;
    double b = 2*(i*(x_a-x_b)+j*(y_a-y_b)+k*(z_a-z_b));
    double c = (x_a-x_b)*(x_a-x_b)+(y_a-y_b)*(y_a-y_b)+(z_a-z_b)*(z_a-z_b)-r*r;

    double discriminant = b*b-4*a*c;
    if (discriminant <= 0) {
        return NAN; //* Nullpo(int)
    }

    double sqrt_discriminant = sqrt(discriminant);
    double t1 = (-b-sqrt_discriminant)/(2*a);
    double t2 = (-b+sqrt_discriminant)/(2*a);
    return t1>=0 ? t1 : t2;
}

#endif