#include <stdio.h>

#include "utils.h"

#include "color.h"
#include "ray.h"
#include "sphere.h"


Color_f get_ray_color(const Ray ray, const double scalar) { //! Placeholder
    static double biggest = 0;
    static double smallest = 99999;

    Ray scaled_ray = ray_multiplied_by_constant(ray, scalar);
    if (vector_get_length(scaled_ray.direction_vector) > biggest) {
        //printf("b %f\n", biggest);
        biggest = vector_get_length(scaled_ray.direction_vector);
    }
    if (vector_get_length(scaled_ray.direction_vector) < smallest) {
        //printf("s %f\n", smallest);
        smallest = vector_get_length(scaled_ray.direction_vector);
    }

    //printf("pre-proc: %f\npost-proc: %f\ncolor: %f\n\n", vector_get_length(ray.direction_vector), (vector_get_length(ray.direction_vector)-8.180873), ((vector_get_length(ray.direction_vector)-8.180873)/(10.732682-8.180873)));

    return (Color_f) {.red = ((vector_get_length(scaled_ray.direction_vector)-2.280137)/(5.283132-2.280137)), .green = 0, .blue = 0};
}