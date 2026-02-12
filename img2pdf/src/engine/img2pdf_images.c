#include <stdlib.h>
#include <string.h>

#include "img2pdf/img2pdf.h"
#include "img2pdf/error.h"
#include "img2pdf/img2pdf_internal.h"

IMG2PDF_API int img2pdf_add_image(
    img2pdf_ctx *ctx,
    const char *image_path)
{
    if (!ctx || !image_path)
        return IMG2PDF_ERR_INVALID_ARGUMENT;

    img2pdf_ctx_internal *c = (img2pdf_ctx_internal *)ctx;

    if (c->image_count == c->image_capacity)
    {
        size_t new_cap = c->image_capacity ? c->image_capacity * 2 : 8;
        char **tmp = realloc(c->images, new_cap * sizeof(char *));
        if (!tmp)
            return IMG2PDF_ERR_NO_MEMORY;

        c->images = tmp;
        c->image_capacity = new_cap;
    }

    char *copy = strdup(image_path);
    if (!copy)
        return IMG2PDF_ERR_NO_MEMORY;

    c->images[c->image_count++] = copy;
    return IMG2PDF_OK;
}
