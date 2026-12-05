#include <stdio.h>

#include "utils.h"
#include "data_structures.h"


Color_f get_ray_color(const Vector normal_vector) { //! Placeholder
    return (Color_f) { .red = normal_vector.x/2+0.5, .green = normal_vector.y/2+0.5, .blue = normal_vector.z/2+0.5 };    
}