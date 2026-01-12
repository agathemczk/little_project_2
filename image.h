#ifndef IMAGE_H
#define IMAGE_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

#define IMAGE_WIDTH 900
#define IMAGE_HEIGHT 600

#define MAX_ITER 1000
#define X_MIN -2.0
#define Y_MIN -1.0
#define X_MAX 1.0

typedef struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} Color;

typedef struct {
    int width;
    int height;
    double Xmin, Xmax;
    double Ymin, Ymax;
    double scale;
    double pixwidth;
    int* convrg;
} MandelPic;

Color palette(int c);
int convergence(double x, double y);

MandelPic* new_mandel(int width, int height, double Xmin, double Ymin, double scale);
void delete_mandel(MandelPic* m);
void save_mandel(MandelPic* m, const char* filename);

int interpolate(MandelPic* m, double x, double y);
void compute_mandel(MandelPic* m, MandelPic* prev);

#endif