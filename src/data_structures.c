#include "data_structures.h"

#include <stdlib.h>

void add_sphere(Sphere sphere, Objects *objects) {
    if (objects->spheres_arr.capacity == objects->spheres_arr.curr_size) {
        objects->spheres_arr.capacity*=2; //? Doubles the capacity if it's insufficient
        objects->spheres_arr.spheres = realloc(objects->spheres_arr.spheres, sizeof(Sphere)*objects->spheres_arr.capacity);
    }

    objects->spheres_arr.spheres[objects->spheres_arr.curr_size] = sphere;
    objects->spheres_arr.curr_size++;
}

void color_image_i_in_one_color(Image *image, Color_i color) {
    for (unsigned int y=0; y<image->dimensions.height; y++) {
        for (unsigned int x=0; x<image->dimensions.width; x++) {
            image->image_buffer_i[get_image_pixel_buffer_index(x, y, image)] = color;
        }
    }
}