// // img2pdf/src/engine/png_loader.c

#include <stdio.h>
#include <stdlib.h>
#include <png.h>

#include "internal/png_loader.h"

int load_png(const char *path, image_t *out)
{
    if (!path || !out)
        return -1;

    FILE *fp = fopen(path, "rb");
    if (!fp)
        return -1;

    png_structp png = png_create_read_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
    if (!png)
    {
        fclose(fp);
        return -1;
    }

    png_infop info = png_create_info_struct(png);
    if (!info)
    {
        png_destroy_read_struct(&png, NULL, NULL);
        fclose(fp);
        return -1;
    }

    if (setjmp(png_jmpbuf(png)))
    {
        png_destroy_read_struct(&png, &info, NULL);
        fclose(fp);
        return -1;
    }

    png_init_io(png, fp);
    png_read_info(png, info);

    png_uint_32 width, height;
    int bit_depth, color_type;

    png_get_IHDR(png, info,
                 &width, &height,
                 &bit_depth, &color_type,
                 NULL, NULL, NULL);

    /* --- Normalize PNG --- */

    if (bit_depth == 16)
        png_set_strip_16(png);

    if (color_type == PNG_COLOR_TYPE_PALETTE)
        png_set_palette_to_rgb(png);

    if (color_type == PNG_COLOR_TYPE_GRAY && bit_depth < 8)
        png_set_expand_gray_1_2_4_to_8(png);

    if (png_get_valid(png, info, PNG_INFO_tRNS))
        png_set_tRNS_to_alpha(png);

    png_read_update_info(png, info);

    color_type = png_get_color_type(png, info);
    int has_alpha = color_type & PNG_COLOR_MASK_ALPHA;

    out->width = (int)width;
    out->height = (int)height;
    out->channels = 3; /* PDF RGB */
    out->format = IMG_FMT_PNG;

    size_t rowbytes = png_get_rowbytes(png, info);

    png_bytep *rows = malloc(sizeof(png_bytep) * height);
    if (!rows)
        return -1;

    for (size_t y = 0; y < height; y++)
        rows[y] = malloc(rowbytes);

    png_read_image(png, rows);

    /* Allocate final RGB buffer */
    out->size = width * height * 3;
    out->data = malloc(out->size);

    if (!out->data)
        return -1;

    if (has_alpha)
    {
        out->alpha = malloc(width * height);
        if (!out->alpha)
            return -1;
    }
    else
    {
        out->alpha = NULL;
    }

    /* Convert to RGB (+ optional alpha) */
    for (size_t y = 0; y < height; y++)
    {
        png_bytep row = rows[y];

        for (size_t x = 0; x < width; x++)
        {
            png_bytep px = &row[x * (has_alpha ? 4 : 3)];

            size_t idx = (y * width + x);

            out->data[idx * 3 + 0] = px[0];
            out->data[idx * 3 + 1] = px[1];
            out->data[idx * 3 + 2] = px[2];

            if (has_alpha)
                out->alpha[idx] = px[3];
        }

        free(row);
    }

    free(rows);

    png_destroy_read_struct(&png, &info, NULL);
    fclose(fp);

    return 0;
}

// #include <stdio.h>
// #include <stdlib.h>
// #include <png.h>

// #include "internal/png_loader.h"

// int load_png(const char *path, image_t *out)
// {
//     if (!path || !out)
//         return -1;

//     FILE *fp = fopen(path, "rb");
//     if (!fp)
//         return -1;

//     png_structp png = png_create_read_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
//     if (!png)
//     {
//         fclose(fp);
//         return -1;
//     }

//     png_infop info = png_create_info_struct(png);
//     if (!info)
//     {
//         png_destroy_read_struct(&png, NULL, NULL);
//         fclose(fp);
//         return -1;
//     }

//     if (setjmp(png_jmpbuf(png)))
//     {
//         png_destroy_read_struct(&png, &info, NULL);
//         fclose(fp);
//         return -1;
//     }

//     png_init_io(png, fp);
//     png_read_info(png, info);

//     png_uint_32 width, height;
//     int bit_depth, color_type;

//     png_get_IHDR(png, info,
//                  &width, &height,
//                  &bit_depth, &color_type,
//                  NULL, NULL, NULL);

//     /* Normalize PNG into 8-bit RGB */

//     if (bit_depth == 16)
//         png_set_strip_16(png);

//     if (color_type == PNG_COLOR_TYPE_PALETTE)
//         png_set_palette_to_rgb(png);

//     if (color_type == PNG_COLOR_TYPE_GRAY && bit_depth < 8)
//         png_set_expand_gray_1_2_4_to_8(png);

//     if (png_get_valid(png, info, PNG_INFO_tRNS))
//         png_set_tRNS_to_alpha(png);

//     if (color_type == PNG_COLOR_TYPE_GRAY ||
//         color_type == PNG_COLOR_TYPE_GRAY_ALPHA)
//         png_set_gray_to_rgb(png);

//     png_set_strip_alpha(png);

//     png_read_update_info(png, info);

//     int has_alpha = png_get_color_type(png, info) & PNG_COLOR_MASK_ALPHA;

//     out->alpha = NULL;

//     if (has_alpha)
//     {
//         out->alpha = malloc(width * height);
//     }

//     out->width = (int)width;
//     out->height = (int)height;
//     out->channels = 3;

//     size_t row_bytes = png_get_rowbytes(png, info);
//     size_t total_size = row_bytes * height;

//     out->size = total_size;
//     out->data = malloc(total_size);

//     if (!out->data)
//     {
//         png_destroy_read_struct(&png, &info, NULL);
//         fclose(fp);
//         return -1;
//     }

//     png_bytep *row_pointers = malloc(sizeof(png_bytep) * height);
//     if (!row_pointers)
//     {
//         free(out->data);
//         png_destroy_read_struct(&png, &info, NULL);
//         fclose(fp);
//         return -1;
//     }

//     png_bytep row = row_pointers[y];
//     for (size_t x = 0; x < width; x++)
//     {
//         unsigned char *px = &row[x * 4];
//         out->data[(y * width + x) * 3 + 0] = px[0];
//         out->data[(y * width + x) * 3 + 1] = px[1];
//         out->data[(y * width + x) * 3 + 2] = px[2];

//         if (has_alpha)
//             out->alpha[y * width + x] = px[3];
//     }

//     out->format = IMG_FMT_PNG;

//     for (size_t y = 0; y < height; y++)
//         row_pointers[y] = out->data + y * row_bytes;

//     png_read_image(png, row_pointers);

//     free(row_pointers);
//     png_destroy_read_struct(&png, &info, NULL);
//     fclose(fp);

//     return 0;
// }
