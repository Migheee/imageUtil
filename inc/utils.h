#pragma once

typedef struct {
    unsigned char r,g,b;
} pixel;

typedef struct{
    int offset;
    int width;
    int height;
    int width_scaled;
    int height_scaled;
    pixel **bitmap;
    pixel **medium_bitmap;
    short bit_depth;
} img_info;

img_info retrieve_image_info(int);
void read_field(int, int, void*, int );
void err_exit(char *);
pixel calculate_medium(pixel**, int, int, int, int);
pixel** create_bitmap(int, int);
