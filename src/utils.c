#include "utils.h"

#include <stdio.h>

#include "data_structures.h"


Color_f get_ray_color(const Vector normal_vector) { //! Placeholder
    return (Color_f) { .red = normal_vector.x/2+0.5, .green = normal_vector.y/2+0.5, .blue = normal_vector.z/2+0.5 };    
}

void print_image(const Image *image) {
    unsigned int w = image->dimensions.width;
    unsigned int h = image->dimensions.height;
    
    printf("P3\n%u %u\n255\n", w, h);

    Color_i color;
    for (unsigned int y=0; y<h; y++) {
        for (unsigned int x=0; x<w; x++) {
            color = image->image_buffer_i[get_image_pixel_buffer_index(x, y, image)];
            printf("%d %d %d\n", color.red, color.green, color.blue);
        }
    }
}