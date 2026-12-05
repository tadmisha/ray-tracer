#include <stdio.h>
#include <stdlib.h>

#include "utils.h"
#include "data_structures.h"

#define IMAGE_WIDTH 1920
#define IMAGE_HEIGHT 1080

#define CAMERA_LOCATION_X 0.0
#define CAMERA_LOCATION_Y 0.0
#define CAMERA_LOCATION_Z 0.0

#define VIEWPORT_HEIGHT 5.0
 
#define FOCAL_LENGTH 1.0 //? Distance between camera and viewport

void initialize_image(Image *image) {
    image->dimensions.width = IMAGE_WIDTH;
    image->dimensions.height = IMAGE_HEIGHT;
    image->image_buffer_i = malloc(image->dimensions.width*image->dimensions.height*sizeof(Color_i));
    image->image_buffer_f = malloc(image->dimensions.width*image->dimensions.height*sizeof(Color_f));
}

void initialize_camera(Camera *camera) {
    camera->location = (Point) {.x=CAMERA_LOCATION_X, .y=CAMERA_LOCATION_Y, .z=CAMERA_LOCATION_Z};
}

void initialize_viewport(Viewport *viewport, const Camera *camera, const Image *image) {
    viewport->dimensions.height = VIEWPORT_HEIGHT;
    viewport->dimensions.width = get_viewport_width(viewport->dimensions.height, image->dimensions.width, image->dimensions.height);
    viewport->lefttop_point.x = camera->location.x+FOCAL_LENGTH;
    viewport->lefttop_point.y = camera->location.y+viewport->dimensions.height/2;
    viewport->lefttop_point.z = camera->location.z-viewport->dimensions.width/2;

    Vector horizontal_step = {.x = 0, .y = 0, .z = viewport->dimensions.width/image->dimensions.width};
    Vector vertical_step = {.x = 0, .y = -viewport->dimensions.height/image->dimensions.height, .z = 0};
    viewport->step.horizontal = horizontal_step;
    viewport->step.vertical = vertical_step;
}

void clean_up(Image *image) {
    free(image->image_buffer_i);
    free(image->image_buffer_f);
}

int main() {
    Image image;
    Camera camera;
    Viewport viewport;
    
    initialize_image(&image);
    initialize_camera(&camera);
    initialize_viewport(&viewport, &camera, &image);

    Sphere sphere1 = { .center = (Point) {.x = 7, .y = 2, .z = 0}, .radius = 5 };

    Vector viewport_pixel_point_dir;
    Point viewport_pixel_point;
    Ray viewport_pixel_point_ray;
    double viewport_pixel_point_ray_and_obj_intersection_scalar;
    Point intersection_point_on_obj;
    Vector normal_vector_to_obj;
    Color_i viewport_ray_color_i;
    
    printf("P3\n%u %u\n255\n", image.dimensions.width, image.dimensions.height);
    for (unsigned int y=0; y<image.dimensions.height; y++) {
        for (unsigned int x=0; x<image.dimensions.width; x++) {
            viewport_pixel_point_dir.x = (x+0.5)*viewport.step.horizontal.x + (y+0.5)*viewport.step.vertical.x;
            viewport_pixel_point_dir.y = (x+0.5)*viewport.step.horizontal.y + (y+0.5)*viewport.step.vertical.y;
            viewport_pixel_point_dir.z = (x+0.5)*viewport.step.horizontal.z + (y+0.5)*viewport.step.vertical.z;

            viewport_pixel_point = get_point_by_adding_vector(viewport.lefttop_point, viewport_pixel_point_dir);
            viewport_pixel_point_ray = get_ray_between_two_points(camera.location, viewport_pixel_point);

            viewport_pixel_point_ray_and_obj_intersection_scalar = get_ray_sphere_intersection(sphere1, viewport_pixel_point_ray);
            
            if (viewport_pixel_point_ray_and_obj_intersection_scalar >= 0 && !isnan(viewport_pixel_point_ray_and_obj_intersection_scalar)) {
                viewport_pixel_point_ray.direction_vector = vector_multiplied_by_number(viewport_pixel_point_ray.direction_vector, viewport_pixel_point_ray_and_obj_intersection_scalar);
                
                intersection_point_on_obj = point_from_ray(viewport_pixel_point_ray);
                normal_vector_to_obj = vector_between_two_points(sphere1.center, intersection_point_on_obj);
                normal_vector_to_obj = vector_to_unit_vector(normal_vector_to_obj);
                viewport_ray_color_i = convert_color_f_to_i(get_ray_color(normal_vector_to_obj));
            }
            else {
                viewport_ray_color_i = (Color_i) {.red=255, .green=255, .blue=255};
            }
            

            printf("%d %d %d\n", viewport_ray_color_i.red, viewport_ray_color_i.green, viewport_ray_color_i.blue);
        }
    }


    clean_up(&image);
    
    return 0;
}
