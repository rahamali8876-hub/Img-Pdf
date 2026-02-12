// img2pdf/src/app/app.c

#include "../include/app/app.h"
// #include "../include/img2pdf/img2pdf.h"
#include "../include/img2pdf/error.h"
#include "img2pdf/img2pdf.h"

int app_run_job(img2pdf_job_t *job)
{
    if (!job || job->image_count == 0 || !job->output_pdf)
        return ERR_INVALID_ARGUMENT;

    return img2pdf_run(job);
}
