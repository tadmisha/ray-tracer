#include "data_structures.h"

#include "scene.h"

void initialize_scene(Objects *objects) {
    add_sphere((Sphere) { .center = (Point) {.x = 12, .y = 3, .z = 0}, .radius = 5, .color_f = {1.0, 0.0, 0.0}}, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 5, .y = 1, .z = -7}, .radius = 2, .color_f = {0.0, 1.0, 0.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 6, .y = -2, .z = 3}, .radius = 1, .color_f = {0.0, 0.0, 1.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 4.5, .y = 3, .z = 4.5}, .radius = 2.5, .color_f = {0.251, 0.251, 1.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 31, .y = -10, .z = -7}, .radius = 9, .color_f = {1.0, 0.0, 1.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 7, .y = -4, .z = 6}, .radius = 4, .color_f = {1.0, 1.0, 0.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -42, .y = 8, .z = 12}, .radius = 5, .color_f = {1.0, 0.314, 0.471} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -18, .y = -15, .z = -9}, .radius = 3, .color_f = {0.078, 0.706, 1.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -65, .y = 4, .z = 22}, .radius = 8, .color_f = {0.706, 0.157, 1.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -5, .y = 18, .z = -14}, .radius = 2, .color_f = {1.0, 0.824, 0.118} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 3, .y = -22, .z = 16}, .radius = 6, .color_f = {0.314, 1.0, 0.392} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -90, .y = -8, .z = -5}, .radius = 4, .color_f = {1.0, 0.157, 0.157} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 52, .y = 25, .z = 30}, .radius = 9, .color_f = {0.157, 0.392, 1.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -12, .y = 35, .z = 8}, .radius = 3, .color_f = {1.0, 0.510, 0.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 18, .y = -35, .z = -25}, .radius = 7, .color_f = {0.588, 0.0, 1.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -30, .y = 12, .z = -32}, .radius = 2, .color_f = {0.0, 1.0, 0.863} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 75, .y = -18, .z = 5}, .radius = 5, .color_f = {1.0, 0.196, 0.706} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -55, .y = 28, .z = -18}, .radius = 10, .color_f = {0.784, 1.0, 0.196} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 8, .y = 42, .z = -6}, .radius = 4, .color_f = {1.0, 1.0, 1.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -8, .y = -48, .z = 28}, .radius = 6, .color_f = {0.392, 0.196, 0.784} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 110, .y = 10, .z = -35}, .radius = 12, .color_f = {1.0, 0.392, 0.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -25, .y = 5, .z = 45}, .radius = 3, .color_f = {0.196, 0.784, 1.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 2, .y = -12, .z = -42}, .radius = 8, .color_f = {1.0, 0.0, 0.588} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -115, .y = 40, .z = 12}, .radius = 5, .color_f = {0.471, 1.0, 0.314} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 45, .y = -5, .z = 55}, .radius = 4, .color_f = {1.0, 0.706, 0.235} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -3, .y = 8, .z = 3}, .radius = 1.5, .color_f = {0.314, 0.314, 1.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -72, .y = -30, .z = 35}, .radius = 11, .color_f = {1.0, 0.314, 0.314} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 95, .y = 45, .z = 10}, .radius = 3, .color_f = {0.0, 1.0, 0.392} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -15, .y = 55, .z = -25}, .radius = 7, .color_f = {0.706, 0.392, 1.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 28, .y = -60, .z = 5}, .radius = 2, .color_f = {1.0, 0.863, 0.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -130, .y = -12, .z = -45}, .radius = 9, .color_f = {0.157, 0.706, 1.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 60, .y = 15, .z = -70}, .radius = 6, .color_f = {1.0, 0.0, 1.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -38, .y = 70, .z = 15}, .radius = 4, .color_f = {0.392, 1.0, 0.784} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 12, .y = -75, .z = -18}, .radius = 10, .color_f = {1.0, 0.471, 0.196} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -95, .y = 22, .z = 65}, .radius = 3, .color_f = {0.314, 0.588, 1.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 145, .y = -30, .z = -12}, .radius = 13, .color_f = {0.784, 1.0, 0.392} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -22, .y = -5, .z = 72}, .radius = 5, .color_f = {1.0, 0.196, 0.196} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 5, .y = 90, .z = 40}, .radius = 8, .color_f = {0.196, 1.0, 1.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -160, .y = 15, .z = 8}, .radius = 6, .color_f = {1.0, 0.588, 0.784} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 80, .y = -55, .z = 75}, .radius = 4, .color_f = {0.392, 0.784, 0.196} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -45, .y = -85, .z = -30}, .radius = 12, .color_f = {0.706, 0.0, 0.392} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 35, .y = 65, .z = -55}, .radius = 3, .color_f = {1.0, 1.0, 0.314} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -8, .y = 110, .z = -12}, .radius = 5, .color_f = {0.0, 0.706, 1.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 125, .y = 5, .z = 50}, .radius = 7, .color_f = {1.0, 0.314, 0.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -75, .y = 50, .z = -80}, .radius = 4, .color_f = {0.392, 1.0, 0.392} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 15, .y = -100, .z = 65}, .radius = 9, .color_f = {0.588, 0.392, 1.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -185, .y = -45, .z = 25}, .radius = 15, .color_f = {1.0, 0.784, 0.196} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 55, .y = 115, .z = -25}, .radius = 6, .color_f = {0.196, 0.588, 1.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -32, .y = 18, .z = -95}, .radius = 8, .color_f = {1.0, 0.0, 0.392} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 170, .y = 35, .z = 15}, .radius = 5, .color_f = {0.0, 1.0, 0.588} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -105, .y = -70, .z = 90}, .radius = 10, .color_f = {0.784, 0.196, 1.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 25, .y = 30, .z = -120}, .radius = 3, .color_f = {1.0, 0.392, 0.392} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -12, .y = -125, .z = -45}, .radius = 7, .color_f = {0.314, 1.0, 0.706} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 200, .y = -15, .z = -65}, .radius = 11, .color_f = {1.0, 0.706, 0.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = -60, .y = 95, .z = 55}, .radius = 4, .color_f = {0.471, 0.314, 1.0} }, objects);
    add_sphere((Sphere) { .center = (Point) {.x = 90, .y = -120, .z = -20}, .radius = 6, .color_f = {0.0, 0.784, 1.0} }, objects);
}