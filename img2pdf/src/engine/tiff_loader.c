// img2pdf/src/engine/tiff_loader.c
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <tiffio.h>

#include "internal/image_types.h"

int load_tiff(const char *path, image_t *out)
{
    if (!path || !out)
        return -1;

    TIFF *tif = TIFFOpen(path, "r");
    if (!tif)
        return -1;

    uint32_t w = 0, h = 0;

    if (!TIFFGetField(tif, TIFFTAG_IMAGEWIDTH, &w) ||
        !TIFFGetField(tif, TIFFTAG_IMAGELENGTH, &h))
    {
        TIFFClose(tif);
        return -1;
    }

    uint32_t *raster = (uint32_t *)_TIFFmalloc(w * h * sizeof(uint32_t));
    if (!raster)
    {
        TIFFClose(tif);
        return -1;
    }

    if (!TIFFReadRGBAImage(tif, w, h, raster, 0))
    {
        _TIFFfree(raster);
        TIFFClose(tif);
        return -1;
    }

    out->width = (int)w;
    out->height = (int)h;
    out->channels = 3;
    out->size = w * h * 3;
    out->format = IMG_FMT_TIFF;

    out->data = malloc(out->size);
    out->alpha = malloc(w * h);

    if (!out->data)
    {
        _TIFFfree(raster);
        TIFFClose(tif);
        return -1;
    }

    /* Convert ABGR → RGB (+ alpha) */
    for (uint32_t i = 0; i < w * h; i++)
    {
        uint32_t px = raster[i];

        uint8_t r = TIFFGetR(px);
        uint8_t g = TIFFGetG(px);
        uint8_t b = TIFFGetB(px);
        uint8_t a = TIFFGetA(px);

        out->data[i * 3 + 0] = r;
        out->data[i * 3 + 1] = g;
        out->data[i * 3 + 2] = b;

        if (out->alpha)
            out->alpha[i] = a;
    }

    _TIFFfree(raster);
    TIFFClose(tif);

    return 0;
}
