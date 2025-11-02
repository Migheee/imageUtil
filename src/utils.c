#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>


img_info retrieve_image_info(int fd){
    img_info img;

    read_field(fd, 10, &img.offset, sizeof(int));
    read_field(fd, 18, &img.width, sizeof(int));
    read_field(fd, 22, &img.height, sizeof(int));
    read_field(fd, 28, &img.bit_depth, sizeof(short));

    return img;

}


void err_exit(char * error){
    printf("%s\n", error);
    exit(-1);
}

void read_field(int fd, int offset, void* field, int size){
    lseek(fd, offset, SEEK_SET);
    if(read(fd, field, size) < size) err_exit("Failed to read field");
}

pixel calculate_medium(pixel **bitmap, int start_y, int start_x, int height_s, int width_s) {
    pixel px;
    int sum_r = 0, sum_g = 0, sum_b = 0;

    for (int i = 0; i < height_s; i++) {
        for (int j = 0; j < width_s; j++) {
            sum_r += bitmap[start_y + i][start_x + j].r;
            sum_g += bitmap[start_y + i][start_x + j].g;
            sum_b += bitmap[start_y + i][start_x + j].b;
        }
    }

    int total = height_s * width_s;
    px.r = sum_r / total;
    px.g = sum_g / total;
    px.b = sum_b / total;


    return px;
}

pixel** create_bitmap(int nrows, int ncols){
    pixel **bitmap;
    bitmap = (pixel**) malloc(nrows * sizeof(pixel*));
    if(bitmap == NULL)
        err_exit("Cannot Allocate memory");
    for(int i = 0; i < nrows; i++){
        bitmap[i] = (pixel*) malloc(ncols * sizeof(pixel));
        if(bitmap[i] == NULL)
            err_exit("Cannot Allocate memory");
    }

    return bitmap;
}
