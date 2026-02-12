// img2pdf/src/engine/img2pdf.c

#include <stdlib.h>
#include <string.h>

#include "img2pdf/img2pdf.h"
#include "img2pdf/error.h"

#include "img2pdf/img2pdf_internal.h"
#include "internal/jpeg_loader.h"
#include "internal/pdf_writer.h"

// /* forward declarations (internal) */

// #include "jpeg_loader.h"
// #include "pdf_writer.h"

/* forward declarations (internal) */
int metadata_set_title(img2pdf_ctx_internal *, const char *);
int metadata_set_author(img2pdf_ctx_internal *, const char *);

/* -----------------------------------------
 * Context lifecycle
 * ----------------------------------------- */

IMG2PDF_API img2pdf_ctx *img2pdf_create(void)
{
    img2pdf_ctx_internal *ctx = calloc(1, sizeof(*ctx));
    return (img2pdf_ctx *)ctx;
}

IMG2PDF_API void img2pdf_destroy(img2pdf_ctx *ctx)
{
    if (!ctx)
        return;

    img2pdf_ctx_internal *c = (img2pdf_ctx_internal *)ctx;

    for (size_t i = 0; i < c->image_count; i++)
        free(c->images[i]);

    free(c->images);
    free(c->title);
    free(c->author);
    free(c);
}

IMG2PDF_API void img2pdf_reset(img2pdf_ctx *ctx)
{
    if (!ctx)
        return;

    img2pdf_ctx_internal *c = (img2pdf_ctx_internal *)ctx;

    for (size_t i = 0; i < c->image_count; i++)
        free(c->images[i]);

    free(c->images);
    c->images = NULL;
    c->image_count = 0;
    c->image_capacity = 0;

    free(c->title);
    free(c->author);
    c->title = NULL;
    c->author = NULL;
}

IMG2PDF_API void img2pdf_set_progress_callback(
    img2pdf_ctx *ctx,
    img2pdf_progress_cb cb,
    void *user_data)
{
    if (!ctx)
        return;

    img2pdf_ctx_internal *c = (img2pdf_ctx_internal *)ctx;
    c->progress_cb = cb;
    c->progress_user_data = user_data;
}
