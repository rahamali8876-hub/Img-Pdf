// img2pdf/src/engine/webp_loader.c

#include <stdio.h>
#include <stdlib.h>
#include <webp/decode.h>

#include "internal/image_types.h"

int load_webp(const char *path, image_t *out)
{
    if (!path || !out)
        return -1;

    FILE *f = fopen(path, "rb");
    if (!f)
        return -1;

    fseek(f, 0, SEEK_END);
    size_t size = ftell(f);
    rewind(f);

    unsigned char *buf = malloc(size);
    if (!buf)
    {
        fclose(f);
        return -1;
    }

    if (fread(buf, 1, size, f) != size)
    {
        free(buf);
        fclose(f);
        return -1;
    }

    fclose(f);

    int w = 0, h = 0;

    if (!WebPGetInfo(buf, size, &w, &h))
    {
        free(buf);
        return -1;
    }

    uint8_t *rgba = WebPDecodeRGBA(buf, size, &w, &h);
    free(buf);

    if (!rgba)
        return -1;

    out->width = w;
    out->height = h;
    out->channels = 3;
    out->size = w * h * 3;
    out->format = IMG_FMT_WEBP;

    out->data = malloc(out->size);
    if (!out->data)
    {
        WebPFree(rgba);
        return -1;
    }

    out->alpha = malloc(w * h);

    for (int i = 0; i < w * h; i++)
    {
        out->data[i * 3 + 0] = rgba[i * 4 + 0];
        out->data[i * 3 + 1] = rgba[i * 4 + 1];
        out->data[i * 3 + 2] = rgba[i * 4 + 2];

        if (out->alpha)
            out->alpha[i] = rgba[i * 4 + 3];
    }

    WebPFree(rgba);

    return 0;
}

// #include <webp/decode.h>
// #include "internal/image_types.h"

// int load_webp(const char *path, image_t *out)
// {
//     FILE *f = fopen(path, "rb");
//     fseek(f, 0, SEEK_END);
//     size_t size = ftell(f);
//     rewind(f);

//     unsigned char *buf = malloc(size);
//     fread(buf, 1, size, f);
//     fclose(f);

//     int w, h;
//     unsigned char *rgb = WebPDecodeRGB(buf, size, &w, &h);

//     out->width = w;
//     out->height = h;
//     out->channels = 3;
//     out->data = rgb;
//     out->size = w * h * 3;
//     out->format = IMG_FMT_WEBP;

//     free(buf);
//     return 0;
// }
