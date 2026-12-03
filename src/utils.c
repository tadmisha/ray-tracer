#include "utils.h"
#include <stdio.h>

#include "ray.h"
#include "color.h"

Color_f get_ray_color(const Ray ray) { //! Placeholder
    static double biggest=0.0;
    if (vector_get_length(ray.direction_vector)>biggest) {
        biggest = vector_get_length(ray.direction_vector);
        //printf("%f", biggest);
    }
    return (Color_f) {.red = vector_get_length(ray.direction_vector)/5.193356, .green = 0, .blue = 0};

}