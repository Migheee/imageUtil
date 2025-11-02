#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#include "utils.h"

int main(int argc, char **argv){
    if(argc != 4){
        printf("Usage: %s <bmp_img_path> <width_scale> <height_scale>\n", argv[0]);
        exit(-1);
    }

    int fd;

    char alpha;
    
    fd = open(argv[1], O_RDONLY);
    if(fd < 0) err_exit("Failed to open file"); 

    img_info img = retrieve_image_info(fd);


    printf("%d %d %d\n", img.bit_depth, img.width, img.height);

    lseek(fd, img.offset, SEEK_SET);


    img.bitmap = create_bitmap(img.height, img.width);

    int row_size = ((img.bit_depth * img.width + 31) / 32) * 4;
    int pixel_data_bytes = img.width * (img.bit_depth / 8);
    int padding_bytes = row_size - pixel_data_bytes;

    for(int i = 0; i < img.height; i++){
        for(int j = 0; j < img.width; j++){
            pixel px;
            read(fd, &px.b, sizeof(char));
            read(fd, &px.g, sizeof(char));
            read(fd, &px.r, sizeof(char));
            if(img.bit_depth == 32)
                read(fd, &alpha, sizeof(char));
            img.bitmap[img.height - 1 - i][j] = px;
        }

        lseek(fd, padding_bytes, SEEK_CUR);

    }

    close(fd);
    img.height = img.height - (img.height % atoi(argv[2]));
    img.width  = img.width  - (img.width  % atoi(argv[3]));

    img.height_scaled = img.height / atoi(argv[2]);
    img.width_scaled  = img.width  / atoi(argv[3]);

    img.medium_bitmap = create_bitmap(img.height_scaled, img.width_scaled);

    int a=0;
    for(int i = 0; i < img.height; i+=atoi(argv[2])){
        for(int j = 0, m = 0; j < img.width; j+=atoi(argv[3]), m++){
            img.medium_bitmap[a][m] = calculate_medium(img.bitmap, i, j, atoi(argv[2]), atoi(argv[3]));
        }
        a+=1;
    }

    char *output = ".,-~:;=!*#$@";
    for(int i = 0; i < img.height/atoi(argv[2]); i++){
        for(int j = 0; j < img.width/atoi(argv[3]); j++){
            int brightness = 0.2126*(int)img.medium_bitmap[i][j].r+ 0.7152*(int)img.medium_bitmap[i][j].g + 0.0722*(int)img.medium_bitmap[i][j].b;
            int b_norm = brightness * 12 / 255;
            printf("%c", output[b_norm]);
        }
        printf("\n");
    }
    printf("%d", (int)strlen(output));
}

