#include <stdio.h>
#include <stdlib.h>

#include "utils.h"
#include "data_structures/camera.h"
#include "data_structures/color.h"
#include "data_structures/image.h"
#include "data_structures/point.h"
#include "data_structures/ray.h"
#include "data_structures/vector.h"
#include "data_structures/viewport.h"


int main() {
    int image_width = 1920;
    int image_height = 1080;
    
    Point camera_location = {.x=0.0, .y=0.0, .z=0.0};
    double focal_length = 1.0; //? Distance between camera and viewport
    
    
    Image image = {.dimensions.width = image_width, .dimensions.height = image_height};
    image.pixels = malloc(image.dimensions.width*image.dimensions.height*sizeof(Color_i));

    Camera camera = {.location = camera_location};

    double viewport_height = 5.0;
    Viewport viewport;
    viewport.dimensions.height = viewport_height;
    viewport.dimensions.width = viewport_get_width(viewport.dimensions.height, image.dimensions.width, image.dimensions.height);
    viewport.lefttop_point.x = camera.location.x+focal_length;
    viewport.lefttop_point.y = camera.location.y+viewport.dimensions.height/2;
    viewport.lefttop_point.z = camera.location.z-viewport.dimensions.width/2;

    Vector horizontal_step = {.x = 0, .y = 0, .z = viewport.dimensions.width/image.dimensions.width};
    Vector vertical_step = {.x = 0, .y = -viewport.dimensions.height/image.dimensions.height, .z = 0};
    viewport.step.horizontal = horizontal_step;
    viewport.step.vertical = vertical_step;

    printf("P3\n%d %d\n255\n", image.dimensions.width, image.dimensions.height);


    Vector viewport_pixel_point_dir;
    Point viewport_pixel_point;
    Ray viewport_point_ray;
    Color_i viewport_ray_color_i;

    for (unsigned int y=0; y<image.dimensions.height; y++) {
        for (unsigned int x=0; x<image.dimensions.width; x++) {
            viewport_pixel_point_dir.x = (x+0.5)*viewport.step.horizontal.x + (y+0.5)*viewport.step.vertical.x;
            viewport_pixel_point_dir.y = (x+0.5)*viewport.step.horizontal.y + (y+0.5)*viewport.step.vertical.y;
            viewport_pixel_point_dir.z = (x+0.5)*viewport.step.horizontal.z + (y+0.5)*viewport.step.vertical.z;

            viewport_pixel_point = get_point_by_adding_vector(viewport.lefttop_point, viewport_pixel_point_dir);

            viewport_point_ray = get_ray_between_two_points(camera.location, viewport_pixel_point);

            //viewport_ray_color_i = color_f_to_i(get_ray_color((Ray) {.direction_vector = vector_to_unit_vector(get_ray_between_two_points(camera.location, viewport_point).direction_vector), .origin_point = camera.location}));
            viewport_ray_color_i = color_f_to_i(get_ray_color(viewport_point_ray));
            printf("%d %d %d\n", viewport_ray_color_i.red, viewport_ray_color_i.green, viewport_ray_color_i.blue);
        }
    }


    return 0;
}
