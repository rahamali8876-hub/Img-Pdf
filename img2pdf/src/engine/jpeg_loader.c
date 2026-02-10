
#include <stdio.h>
#include <stdlib.h>
#include <jpeglib.h>

#include "../include/jpeg_loader.h"

int load_jpeg(const char *path, image_t *out)
{
    FILE *fp = fopen(path, "rb");
    if (!fp)
    {
        return -1;
    }

    struct jpeg_decompress_struct cinfo;
    struct jpeg_error_mgr jerr;

    cinfo.err = jpeg_std_error(&jerr);
    jpeg_create_decompress(&cinfo);

    jpeg_stdio_src(&cinfo, fp);
    jpeg_read_header(&cinfo, TRUE);

    jpeg_start_decompress(&cinfo);

    out->width = cinfo.output_width;
    out->height = cinfo.output_height;
    out->channels = cinfo.output_components;

    size_t row_stride = out->width * out->channels;
    out->data = (uint8_t *)malloc(row_stride * out->height);

    if (!out->data)
    {
        jpeg_destroy_decompress(&cinfo);
        fclose(fp);
        return -2;
    }

    while (cinfo.output_scanline < cinfo.output_height)
    {
        uint8_t *row_ptr = out->data +
                           cinfo.output_scanline * row_stride;

        jpeg_read_scanlines(&cinfo, &row_ptr, 1);
    }

    jpeg_finish_decompress(&cinfo);
    jpeg_destroy_decompress(&cinfo);
    fclose(fp);

    return 0;
}

void free_image(image_t *img)
{
    if (img && img->data)
    {
        free(img->data);
        img->data = NULL;
    }
}
