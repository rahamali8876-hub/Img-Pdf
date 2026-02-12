#include "img2pdf/img2pdf.h"
#include "img2pdf/error.h"
#include "img2pdf/img2pdf_internal.h"

int metadata_set_title(img2pdf_ctx_internal *, const char *);
int metadata_set_author(img2pdf_ctx_internal *, const char *);

IMG2PDF_API int img2pdf_set_title(
    img2pdf_ctx *ctx,
    const char *title)
{
    if (!ctx)
        return IMG2PDF_ERR_INVALID_ARGUMENT;

    return metadata_set_title(
        (img2pdf_ctx_internal *)ctx,
        title);
}

IMG2PDF_API int img2pdf_set_author(
    img2pdf_ctx *ctx,
    const char *author)
{
    if (!ctx)
        return IMG2PDF_ERR_INVALID_ARGUMENT;

    return metadata_set_author(
        (img2pdf_ctx_internal *)ctx,
        author);
}
