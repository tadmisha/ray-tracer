#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "utils.h"
#include "data_structures.h"
#include "scene.h"

#define IMAGE_WIDTH 1920
#define IMAGE_HEIGHT 1080

#define CAMERA_LOCATION_X -12
#define CAMERA_LOCATION_Y 1.0
#define CAMERA_LOCATION_Z 0.0

#define LIGHT_LOCATION_X -9.0
#define LIGHT_LOCATION_Y 19.0
#define LIGHT_LOCATION_Z 6.0

#define VIEWPORT_HEIGHT 5.0
 
#define FOCAL_LENGTH 4.5 //? Distance between camera and viewport

void initialize_image(Image *image) {
    image->dimensions.width = IMAGE_WIDTH;
    image->dimensions.height = IMAGE_HEIGHT;
    image->image_buffer_i = malloc(image->dimensions.width*image->dimensions.height*sizeof(Color_i));
    //image->image_buffer_f = malloc(image->dimensions.width*image->dimensions.height*sizeof(Color_f));

    color_image_i_in_one_color(image, (Color_i) {.red = 255, .blue = 255, .green = 255});
}

void initialize_camera(Camera *camera) {
    camera->location = (Point) {.x=CAMERA_LOCATION_X, .y=CAMERA_LOCATION_Y, .z=CAMERA_LOCATION_Z};
}

void initialize_light_source(Light_Source *light_source) {
    light_source->location = (Point) {.x=LIGHT_LOCATION_X, .y=LIGHT_LOCATION_Y, .z=LIGHT_LOCATION_Z};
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

void initialize_objects(Objects *objects) {
    Spheres_Dynamic_Arr spheres_dynamic_array = {.capacity = 4, .curr_size = 0};
    spheres_dynamic_array.spheres = malloc(sizeof(Sphere)*spheres_dynamic_array.capacity);

    objects->spheres_arr = spheres_dynamic_array;
}

static inline void find_closest_sphere_intersection(const Objects *objects, const Ray ray, int *smallest_intersection_ray_sphere_idx_ptr, double *smallest_intersection_ray_scalar_ptr, int exception_idx) {
    Sphere sphere;
    int smallest_intersection_ray_sphere_idx = -1; //? Scalar of the ray with which it hits the object (if it does)
    double smallest_intersection_ray_scalar = INFINITY; //? Scalar of the ray with which it hits the object (if it does)

    for (int i=0; i<objects->spheres_arr.curr_size; i++) { //! Right now the sphere that is the last
        if (i==exception_idx) {
            continue;
        }

        sphere = objects->spheres_arr.spheres[i];
            
        double intersection_ray_scalar = get_ray_sphere_intersection(sphere, ray);
        
        if (intersection_ray_scalar >= 0 && smallest_intersection_ray_scalar>intersection_ray_scalar) { //? If there is no intersection, function returns NaN. comparing any number to NaN is false, so it also is filtered by >= 0, no need to filter it out separately; smallest_intersection_ray_scalar is the one which is closest to the camera. If for sphere A it is closer at a certain pixel than sphere B, then sphere B is behind it; so we take the one camera sees.
            smallest_intersection_ray_scalar = intersection_ray_scalar;
            smallest_intersection_ray_sphere_idx = i;
        }
    }

    *smallest_intersection_ray_sphere_idx_ptr = smallest_intersection_ray_sphere_idx;
    *smallest_intersection_ray_scalar_ptr = smallest_intersection_ray_scalar;
}

static inline Color_f shade_ray(const int closest_camera_pixel_ray_intersection_sphere_idx, const double closest_camera_pixel_intersection_scalar,  const Spheres_Dynamic_Arr spheres_arr, const Ray camera_pixel_ray, const Light_Source light_source, const Objects *objects) {
    Sphere sphere = spheres_arr.spheres[closest_camera_pixel_ray_intersection_sphere_idx];
    
    Ray scaled_camera_pixel_ray = {.origin_point = camera_pixel_ray.origin_point, .direction_vector = vector_multiplied_by_number(camera_pixel_ray.direction_vector, closest_camera_pixel_intersection_scalar)};
    Point intersection_point_on_obj = get_ray_endpoint(scaled_camera_pixel_ray);
    Ray ray_from_intersection_point_to_light_source = get_ray_between_two_points(intersection_point_on_obj, light_source.location);
    
    int smallest_intersection_from_hit_point_to_light_source_idx;
    double smallest_intersection_from_hit_point_to_light_source_scalar;

    find_closest_sphere_intersection(objects, ray_from_intersection_point_to_light_source, &smallest_intersection_from_hit_point_to_light_source_idx, &smallest_intersection_from_hit_point_to_light_source_scalar, closest_camera_pixel_ray_intersection_sphere_idx);
    if (smallest_intersection_from_hit_point_to_light_source_idx!=-1) { //? If ray intersects other objects on the way to the light source
        if (smallest_intersection_from_hit_point_to_light_source_scalar < 1) { //? If the scalar is higher than 1, it means the intersection is beyond the light source, so it shouldn't cast a shadow
            return multiply_color_f_by_number(sphere.color_f, 0.1);
        }
    }
    
    Vector normal_vector_to_intersection_point = vector_to_unit_vector(get_vector_between_two_points(sphere.center, intersection_point_on_obj));
    double brightness = cos_between_vectors(ray_from_intersection_point_to_light_source.direction_vector, normal_vector_to_intersection_point);

    if (brightness<0) { return (Color_f) {.red=0.0, .green=0.0, .blue=0.0}; }

    Color_f pixel_color = multiply_color_f_by_number(sphere.color_f, brightness);

    return pixel_color;
}

void clean_up(Image *image, Objects *objects) {
    free(image->image_buffer_i);
    //free(image->image_buffer_f);

    free(objects->spheres_arr.spheres);
}

int main() {
    Image image;
    Camera camera;
    Light_Source light_source;
    Viewport viewport;
    Objects objects;
    
    initialize_image(&image);
    initialize_camera(&camera);
    initialize_light_source(&light_source);
    initialize_viewport(&viewport, &camera, &image); //! As of 10 December, viewport is perpendicular to OX
    initialize_objects(&objects);

    initialize_scene(&objects);

    Vector viewport_pixel_point_dir; //? Vector from the topleft corner of the viewport to a pixel (a point trough which a ray from the camera will go)
    Point viewport_pixel_point; //? A pixel coords (a point trough which a ray from the camera will go)
    Ray camera_pixel_ray; //? Ray from camera to a pixel

    for (unsigned int y=0; y<image.dimensions.height; y++) {
        for (unsigned int x=0; x<image.dimensions.width; x++) {
            viewport_pixel_point_dir.x = (x+0.5)*viewport.step.horizontal.x + (y+0.5)*viewport.step.vertical.x;
            viewport_pixel_point_dir.y = (x+0.5)*viewport.step.horizontal.y + (y+0.5)*viewport.step.vertical.y;
            viewport_pixel_point_dir.z = (x+0.5)*viewport.step.horizontal.z + (y+0.5)*viewport.step.vertical.z;
            
            viewport_pixel_point = get_point_by_adding_vector(viewport.lefttop_point, viewport_pixel_point_dir);
            camera_pixel_ray = get_ray_between_two_points(camera.location, viewport_pixel_point);
            
            double smallest_intersection_ray_scalar; //? Scalar of the ray with which it hits the object (if it does)
            int smallest_intersection_ray_sphere_idx; //? Scalar of the ray with which it hits the object (if it does). If doesnt intersect – -1
            find_closest_sphere_intersection(&objects, camera_pixel_ray, &smallest_intersection_ray_sphere_idx, &smallest_intersection_ray_scalar, -1);
            if (smallest_intersection_ray_sphere_idx != -1) {
                image.image_buffer_i[get_image_pixel_buffer_index(x,y, &image)] = convert_color_f_to_i(shade_ray(smallest_intersection_ray_sphere_idx, smallest_intersection_ray_scalar, objects.spheres_arr, camera_pixel_ray, light_source, &objects));
            }   
        }
    }

    print_image(&image);

    clean_up(&image, &objects);
    
    return 0;
}
