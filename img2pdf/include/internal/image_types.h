// img2pdf/include/internal/image_types.h

#ifndef IMAGE_TYPES_H
#define IMAGE_TYPES_H

#include <stddef.h>

typedef enum
{
    IMG_FMT_JPEG,
    IMG_FMT_PNG,
    IMG_FMT_WEBP,
    IMG_FMT_TIFF
} image_format_t;

typedef enum
{
    IMG_CS_RGB,
    IMG_CS_GRAY
} image_colorspace_t;

typedef struct
{
    int width;
    int height;
    int channels;
    size_t size;

    unsigned char *data;  // RGB or Gray
    unsigned char *alpha; // Optional alpha channel

    image_format_t format;
    image_colorspace_t colorspace;

    const char *original_path; // For direct embedding (JPEG)
} image_t;

#endif

// // #ifndef IMG2PDF_IMAGE_TYPES_H
// // #define IMG2PDF_IMAGE_TYPES_H

// // #include <stddef.h>

// // typedef struct
// // {
// //     unsigned char *data;
// //     int width;
// //     int height;
// //     int channels;
// //     size_t size;
// // } image_t;

// // void free_image(image_t *img);

// // #endif

// #ifndef IMG2PDF_IMAGE_TYPES_H
// #define IMG2PDF_IMAGE_TYPES_H

// #include <stddef.h>

// typedef struct
// {
//     unsigned char *data;
//     int width;
//     int height;
//     int channels;
//     size_t size;
// } image_t;

// void free_image(image_t *img);

// #endif
