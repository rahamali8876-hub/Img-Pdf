// img2pdf/src/engine/jpeg_loader.c

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <jpeglib.h>

#include "internal/jpeg_loader.h"
#include "internal/image_types.h"

/*
 * Load JPEG file into raw RGB buffer.
 * Output buffer is owned by caller and must be freed via free_image().
 */
int load_jpeg(const char *path, image_t *out)
{
    if (!path || !out)
        return -1;

    FILE *fp = fopen(path, "rb");
    if (!fp)
        return -1;

    struct jpeg_decompress_struct cinfo;
    struct jpeg_error_mgr jerr;

    cinfo.err = jpeg_std_error(&jerr);
    jpeg_create_decompress(&cinfo);

    jpeg_stdio_src(&cinfo, fp);
    jpeg_read_header(&cinfo, TRUE);
    jpeg_start_decompress(&cinfo);

    out->width = (int)cinfo.output_width;
    out->height = (int)cinfo.output_height;
    out->channels = (int)cinfo.output_components;

    size_t row_stride = (size_t)out->width * out->channels;
    size_t total_size = row_stride * out->height;

    out->size = total_size;
    out->data = (unsigned char *)malloc(total_size);

    if (!out->data)
    {
        jpeg_destroy_decompress(&cinfo);
        fclose(fp);
        return -2;
    }

    while (cinfo.output_scanline < cinfo.output_height)
    {
        unsigned char *row_ptr =
            out->data + cinfo.output_scanline * row_stride;

        jpeg_read_scanlines(&cinfo, &row_ptr, 1);
    }

    jpeg_finish_decompress(&cinfo);
    jpeg_destroy_decompress(&cinfo);
    fclose(fp);

    return 0;
}
