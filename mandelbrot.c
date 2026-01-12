#include "image.h"

Color palette(int c) {
    Color color = {0, 0, 0};
    if (c == MAX_ITER) return color;

    c = c % 1536;

    if (c <256) {
        color.red = c;
    } 
    
    else if (c < 512) {
        color.red = 255;
        color.green = c - 256;
    } 
    
    else if (c <768) {
        color.red = 767 - c;
        color.green = 255;
    } 
    
    else if (c< 1024) {
        color.green = 255;
        color.blue = c - 768;
    } 
    
    else if (c < 1280) {
        color.green = 1279 - c;
        color.blue = 255;
    } 
    
    else {
        color.red = c - 1280;
        color.blue = 255;
    }
    return color;
}


int convergence(double x, double y) {
    double u_reel = 0.0;
    double u_imag = 0.0;
    
    for (int n = 0; n < MAX_ITER; n++) {
        double r2 = u_reel * u_reel + u_imag * u_imag;
        if (r2 >= 4.0) return n;
        
        double tmp = u_reel * u_reel - u_imag * u_imag + x;
        u_imag = 2 * u_reel * u_imag + y;
        u_reel = tmp;
    }
    return MAX_ITER;
}

MandelPic* new_mandel(int width, int height, double Xmin, double Ymin, double scale) {
    MandelPic* m = malloc(sizeof(MandelPic));
    if (!m) exit(EXIT_FAILURE);

    m->width = width;
    m->height = height;
    m->Xmin = Xmin;
    m->Ymin = Ymin;
    m->scale = scale;
    m->Xmax = Xmin + scale * 3.0;
    m->Ymax = Ymin + scale * 3.0 * (double)height / width;
    m->pixwidth = scale * 3.0 / width;

    m->convrg = malloc(sizeof(int) * width * height);
    if (!m->convrg) {
        free(m);
        exit(EXIT_FAILURE);
    }
    return m;
}

void delete_mandel(MandelPic* m) {
    if (m) {
        free(m->convrg);
        free(m);
    }
}

void save_mandel(MandelPic* m, const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (!file) {
        perror("error opening file");
        exit(EXIT_FAILURE);
    }

    fprintf(file, "P6\n%d %d\n255\n", m->width, m->height);

    for (int i = 0; i < m->width * m->height; i++) {
        Color col = palette(m->convrg[i] * 5); 
        fwrite(&col, 1, 3, file);
    }

    fclose(file);
}


int interpolate(MandelPic* m, double x, double y) {
    double px_d = (x - m->Xmin) / m->pixwidth;
    double py_d = (m->Ymax - y) / m->pixwidth;
    
    int px = (int)px_d;
    int py = (int)py_d;

    if (px < 0 || px >= m->width - 1 || py < 0 || py >= m->height - 1) {
        return -1;
    }

    int idx = py * m->width + px;
    int val1 = m->convrg[idx];
    int val2 = m->convrg[idx + 1];              // (px+1, py)
    int val3 = m->convrg[idx + m->width];       // (px, py+1)
    int val4 = m->convrg[idx + m->width + 1];   // (px+1, py+1)

    if (val1 == val2 && val1 == val3 && val1 == val4) {
        return val1;
    }

    return -1;
}

void compute_mandel(MandelPic* m, MandelPic* prev) {
    for (int y = 0; y < m->height; y++) {
        for (int x = 0; x < m->width; x++) {
            double X = m->Xmin + x * m->pixwidth;
            double Y = m->Ymax - y * m->pixwidth;
            
            int val = -1;

            if (prev != NULL) {
                if ((rand() % 100) != 0) { 
                    val = interpolate(prev, X, Y);
                }
            }

            if (val == -1) {
                val = convergence(X, Y);
            }
            m->convrg[y * m->width + x] = val;
        }
    }
}