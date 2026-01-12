#include "image.h"

int main() {
    srand(time(NULL)); 

    double current_xmin = X_MIN;
    double current_ymin = Y_MIN;
    double current_scale = 1.0;

    double target_x = -0.743643887037151;
    double target_y = 0.13182590420533;
    
    double zoom_speed = 0.90; 
    int num_frames = 100;

    printf("generating %d frames in 'ppm/' directory...\n", num_frames);

    MandelPic* prev_pic = NULL;
    MandelPic* current_pic = new_mandel(IMAGE_WIDTH, IMAGE_HEIGHT, current_xmin, current_ymin, current_scale);
    
    compute_mandel(current_pic, NULL);
    save_mandel(current_pic, "ppm/mandel_001.ppm"); 
    
    prev_pic = current_pic;

    for (int i = 2; i <= num_frames; i++) {
        printf("      > frame %d/%d\n", i, num_frames);

        double width_mapped = current_scale* 3.0;
        double height_mapped = current_scale * 3.0 * (double) IMAGE_HEIGHT / IMAGE_WIDTH;
        
        double center_x = current_xmin + width_mapped / 2.0;
        double center_y = current_ymin + height_mapped/ 2.0;

        double new_center_x = center_x +(target_x - center_x) * 0.1;
        double new_center_y = center_y +(target_y - center_y) * 0.1;
        
        current_scale *= zoom_speed;

        double new_width = current_scale *3.0;
        double new_height = current_scale * 3.0 * (double) IMAGE_HEIGHT / IMAGE_WIDTH;

        current_xmin = new_center_x - new_width/ 2.0;
        current_ymin = new_center_y - new_height / 2.0;

        current_pic = new_mandel(IMAGE_WIDTH, IMAGE_HEIGHT, current_xmin, current_ymin, current_scale);

        compute_mandel(current_pic, prev_pic);

        char filename[64];
        sprintf(filename, "ppm/mandel_%03d.ppm", i);
        save_mandel(current_pic, filename);

        delete_mandel(prev_pic);
        prev_pic = current_pic;
    }

    delete_mandel(prev_pic);
    
    printf("generation on the video in directory ppm/...\n");
    system("ffmpeg -y -framerate 30 -i ppm/mandel_%03d.ppm -c:v libx264 -pix_fmt yuv420p ppm/video.mp4");

    printf("the video is now watchable : ppm/video.mp4\n");

    return 0;
}