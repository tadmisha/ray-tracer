#ifndef IMAGE_H
#define IMAGE_H

#include <stdint.h>
#include "color.h"

typedef struct Dimensions {
    unsigned int width;
    unsigned int height;
} Dimensions;

typedef struct Image {
    struct Dimensions dimensions;
    Color_i *image_buffer_i; //? Image stored as a row of pixels, to access (x, y) need to pixels[y*dimensions.width+x]
    Color_f *image_buffer_f;
} Image;

static inline uint32_t image_get_pixel_buffer_index(unsigned int x, unsigned int y, const Image *image) { return (uint32_t) image->dimensions.width*y + x; }

#endif