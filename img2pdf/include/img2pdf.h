#ifndef IMG2PDF_H
#define IMG2PDF_H

#include <stddef.h>

typedef struct
{
    const char **images;
    size_t image_count;
    const char *output_pdf;

    /* metadata */
    const char *title;
    const char *author;
} img2pdf_job_t;

/* Engine entry point */
int img2pdf_run(const img2pdf_job_t *job);

#endif
