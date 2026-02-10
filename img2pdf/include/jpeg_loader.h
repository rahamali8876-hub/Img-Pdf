// imgtopdf/include/jpeg_loader.h

#ifndef JPEG_LOADER_H
#define JPEG_LOADER_H

#include <stdint.h>

typedef struct
{
    uint32_t width;
    uint32_t height;
    uint8_t channels; // 3 = RGB
    uint8_t *data;    // raw pixel buffer
} image_t;

int load_jpeg(const char *path, image_t *out);
void free_image(image_t *img);

#endif
