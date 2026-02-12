// img2pdf/src/engine/img2pdf_internal.h

// #include "img2pdf.h"
#include "img2pdf/img2pdf.h"
#ifndef IMG2PDF_INTERNAL_H
#define IMG2PDF_INTERNAL_H

#include <stddef.h>

// typedef struct
// {
//     char **images;
//     size_t image_count;
//     size_t image_capacity;

//     char *title;
//     char *author;
// } img2pdf_ctx_internal;

typedef struct
{
    char **images;
    size_t image_count;
    size_t image_capacity;

    char *title;
    char *author;

    img2pdf_progress_cb progress_cb;
    void *progress_user_data;

} img2pdf_ctx_internal;

#endif
