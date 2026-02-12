// img2pdf/src/engine/img2pdf.c

#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "internal/image_utils.h"
#include "img2pdf/img2pdf.h"
#include "img2pdf/error.h"
#include "img2pdf/img2pdf_internal.h"
#include "internal/image_loader.h"
#include "internal/pdf_writer.h"
#include "progress.h"
#include "internal/png_loader.h"
#include "internal/image_loader.h"
#include "internal/jpeg_loader.h"
#include "img2pdf/error.h"

/*
 * Case-insensitive string ends-with check
 * Internal utility (not part of public API)
 */
static int ends_with(const char *str, const char *suffix)
{
    if (!str || !suffix)
        return 0;

    size_t str_len = strlen(str);
    size_t suffix_len = strlen(suffix);

    if (suffix_len > str_len)
        return 0;

    const char *str_end = str + str_len - suffix_len;

    while (*suffix)
    {
        if (tolower((unsigned char)*str_end) !=
            tolower((unsigned char)*suffix))
            return 0;

        str_end++;
        suffix++;
    }

    return 1;
}

int load_image(const char *path, image_t *out)
{
    if (!path || !out)
        return IMG2PDF_ERR_INVALID_ARGUMENT;

    /* JPEG support */

    if (ends_with(path, ".jpg") || ends_with(path, ".jpeg"))
        return load_jpeg(path, out);

    if (ends_with(path, ".png"))
        return load_png(path, out);

    /*
     * PNG support will be added later
     * if (ends_with(path, ".png"))
     *     return load_png(path, out);
     */

    return IMG2PDF_ERR_UNSUPPORTED_FORMAT;
}

/* public API */
IMG2PDF_API int img2pdf_write(
    img2pdf_ctx *ctx,
    const char *output_pdf_path)
{
    if (!ctx || !output_pdf_path)
        return IMG2PDF_ERR_INVALID_ARGUMENT;

    img2pdf_ctx_internal *c = (img2pdf_ctx_internal *)ctx;

    if (c->image_count == 0)
        return IMG2PDF_ERR_INVALID_ARGUMENT;

    image_t *images = calloc(c->image_count, sizeof(image_t));
    if (!images)
        return IMG2PDF_ERR_NO_MEMORY;

    /* ---- Phase: loading images ---- */
    progress_emit(
        c,
        IMG2PDF_PHASE_LOADING_IMAGES,
        0,
        (int)c->image_count,
        "Loading images");

    for (size_t i = 0; i < c->image_count; i++)
    {
        progress_emit(
            c,
            IMG2PDF_PHASE_LOADING_IMAGES,
            (int)i + 1,
            (int)c->image_count,
            c->images[i]);

        if (load_image(c->images[i], &images[i]) != 0)
        {
            for (size_t j = 0; j < i; j++)
                free_image(&images[j]);

            free(images);
            return IMG2PDF_ERR_IMAGE_LOAD;
        }
    }

    /* ---- Phase: writing PDF ---- */
    progress_emit(
        c,
        IMG2PDF_PHASE_WRITING_PDF,
        0,
        1,
        "Writing PDF");

    int rc = write_pdf_multi(
        output_pdf_path,
        (const char **)c->images,
        images,
        c->image_count,
        c->title,
        c->author);

    for (size_t i = 0; i < c->image_count; i++)
        free_image(&images[i]);

    free(images);

    /* ---- Phase: done ---- */
    progress_emit(
        c,
        IMG2PDF_PHASE_DONE,
        1,
        1,
        "Done");

    return rc;
}
