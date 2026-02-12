// img2pdf/src/engine/metadata.c

#include <stdlib.h>
#include <string.h>
#include "img2pdf/img2pdf_internal.h"
#include "img2pdf/error.h"

static int set_string(char **dst, const char *src)
{
    if (!src)
        return IMG2PDF_ERR_INVALID_ARGUMENT;

    char *copy = strdup(src);
    if (!copy)
        return IMG2PDF_ERR_NO_MEMORY;

    free(*dst);
    *dst = copy;
    return IMG2PDF_OK;
}

int metadata_set_title(img2pdf_ctx_internal *ctx, const char *title)
{
    return set_string(&ctx->title, title);
}

int metadata_set_author(img2pdf_ctx_internal *ctx, const char *author)
{
    return set_string(&ctx->author, author);
}
