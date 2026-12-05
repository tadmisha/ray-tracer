#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H

#include <math.h>
#include <stdint.h>

typedef struct Vector {
    double x;
    double y;
    double z;
} Vector;

typedef struct Point {
    double x;
    double y;
    double z;
} Point;

typedef struct Camera {
    struct Point location;
} Camera;

typedef struct Color_f { //? Color as floating point numbers for precision in ray tracing calculations
    double red;
    double green;
    double blue;
} Color_f;

typedef struct Color_i { //? Color as 0-255 ints for optimization
    uint8_t red;
    uint8_t green;
    uint8_t blue;
} Color_i;

typedef struct Dimensions {
    unsigned int width;
    unsigned int height;
} Dimensions;

typedef struct Image {
    struct Dimensions dimensions;
    Color_i *image_buffer_i; //? Image stored as a row of pixels, to access (x, y) need to pixels[y*dimensions.width+x]
    Color_f *image_buffer_f;
} Image;

typedef struct Ray { //? A ray that starts at origin point, points at direction of the given vector
    struct Point origin_point;
    struct Vector direction_vector;
} Ray;

typedef struct Viewport_Step {
    struct Vector horizontal;
    struct Vector vertical;
} Viewport_Step;

typedef struct Viewport_Dimensions {
    double width;
    double height;
} Viewport_Dimensions;

typedef struct Viewport {
    struct Point lefttop_point;
    struct Viewport_Dimensions dimensions;
    struct Viewport_Step step;
} Viewport;

typedef struct Sphere {
    Point center;
    double radius;
    Color_i color;
} Sphere;

static inline double get_viewport_width(double height, unsigned int pixel_width, unsigned int pixel_height) { return height*((double) pixel_width/pixel_height); }

static inline uint32_t get_image_pixel_buffer_index(unsigned int x, unsigned int y, const Image *image) { return (uint32_t) image->dimensions.width*y + x; }

static inline Color_i convert_color_f_to_i(const Color_f color_f) { //! Placeholder
    Color_i color_i = {.red = color_f.red > 1 ? 255 : (double) color_f.red*255,
                       .green = color_f.green > 1 ? 255 : (double) color_f.green*255,
                       .blue = color_f.blue > 1 ? 255 : (double) color_f.blue*255};
    return color_i;
}

static inline double get_distance_between_points(const Point point1, const Point point2) {
    return sqrt((point1.x-point2.x)*(point1.x-point2.x)+
                (point1.y-point2.y)*(point1.y-point2.y)+
                (point1.z-point2.z)*(point1.z-point2.z));
}

static inline double get_vector_length(Vector vector) {
    return sqrt(vector.x*vector.x+vector.y*vector.y+vector.z*vector.z);
}

static inline Vector vector_to_unit_vector(Vector vector) {
    double k = 1.0 / get_vector_length(vector);
    Vector unit_vector = {.x = vector.x*k, .y = vector.y*k, .z = vector.z*k};
    return unit_vector;
}

static inline Vector vector_multiplied_by_number(Vector vector, double multiplier) {
    return (Vector) { .x = vector.x*multiplier, .y = vector.y*multiplier, .z = vector.z*multiplier };
}

static inline Ray ray_multiplied_by_number(Ray ray, double k) {
    Ray new_ray = {.origin_point = ray.origin_point, .direction_vector = vector_multiplied_by_number(ray.direction_vector, k) };
    return new_ray;
}

static inline double get_ray_sphere_intersection(const Sphere sphere, const Ray ray) { //? Return the scalar to the vector at the point where the ray intersects the sphere if there is such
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
    if (discriminant < 0) {
        return NAN; //* Nullpo(int)
    }

    double sqrt_discriminant = sqrt(discriminant);
    double t1 = (-b-sqrt_discriminant)/(2*a);
    double t2 = (-b+sqrt_discriminant)/(2*a);
    return t1>=0 ? t1 : t2;
}


#endif