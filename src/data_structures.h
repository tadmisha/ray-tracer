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

typedef struct Light_Source {
    struct Point location;
} Light_Source;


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
    Color_f color_f;
} Sphere;

typedef struct Spheres_Dynamic_Arr {
    struct Sphere *spheres;
    int capacity; //? Maximum size
    int curr_size; //? How many currently
} Spheres_Dynamic_Arr;

typedef struct Objects { //? Stores all objects of different types so it's easier to go through them all when tracing rays
    struct Spheres_Dynamic_Arr spheres_arr;
} Objects;

//! Viewport stuff

static inline double get_viewport_width(double height, unsigned int pixel_width, unsigned int pixel_height) { return height*((double) pixel_width/pixel_height); }

//! ---


//! Image stuff

static inline uint32_t get_image_pixel_buffer_index(unsigned int x, unsigned int y, const Image *image) { return (uint32_t) image->dimensions.width*y + x; }

//! ---


//! Colors stuff

void color_image_i_in_one_color(Image *image, Color_i color);

static inline Color_i convert_color_f_to_i(const Color_f color_f) { //! Placeholder
    Color_i color_i = {.red = color_f.red > 1 ? 255 : (double) color_f.red*255,
                       .green = color_f.green > 1 ? 255 : (double) color_f.green*255,
                       .blue = color_f.blue > 1 ? 255 : (double) color_f.blue*255};
    return color_i;
}

static inline Color_f convert_color_i_to_f(const Color_i color_i) { //! Placeholder
    Color_f color_f = { .red = color_i.red/255.0,
                        .green = color_i.green/255.0,
                        .blue = color_i.blue/255.0};
    return color_f;
}

static inline Color_i multiply_color_i_by_number(const Color_i color_i, const double multiplier) {
    return (Color_i) { .red = color_i.red*multiplier, .green = color_i.green*multiplier, .blue = color_i.blue*multiplier };
}

static inline Color_f multiply_color_f_by_number(const Color_f color_f, const double multiplier) {
    return (Color_f) { .red = color_f.red*multiplier, .green = color_f.green*multiplier, .blue = color_f.blue*multiplier };
}

//! ---


//! Points stuff

static inline double get_distance_between_points(const Point point1, const Point point2) {
    return sqrt((point1.x-point2.x)*(point1.x-point2.x)+
                (point1.y-point2.y)*(point1.y-point2.y)+
                (point1.z-point2.z)*(point1.z-point2.z));
}

//! ---


//! Vector stuff

static inline double get_vector_length(Vector vector) {
    return sqrt(vector.x*vector.x+vector.y*vector.y+vector.z*vector.z);
}

static inline Vector vector_to_unit_vector(Vector vector) {
    double k = 1.0 / get_vector_length(vector);
    Vector unit_vector = {.x = vector.x*k, .y = vector.y*k, .z = vector.z*k};
    return unit_vector;
}

static inline Vector vector_multiplied_by_number(Vector vector, const double multiplier) {
    return (Vector) { .x = vector.x*multiplier, .y = vector.y*multiplier, .z = vector.z*multiplier };
}

static inline double cos_between_vectors(const Vector vector1, const Vector vector2) {
    return (vector1.x*vector2.x+vector1.y*vector2.y+vector1.z*vector2.z)/sqrt((vector1.x*vector1.x + vector1.y*vector1.y + vector1.z*vector1.z)*(vector2.x*vector2.x + vector2.y*vector2.y + vector2.z*vector2.z));
}

//! ---


//! Ray stuff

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

//! ---


//! Sphere stuff

void add_sphere(Sphere sphere, Objects *objects);

//! ---

#endif