// img2pdf/src/engine/img2pdf.c

#include <stdio.h>
#include <stdlib.h> /* malloc, free */

#include "img2pdf.h"
#include "jpeg_loader.h"
#include "pdf_writer.h"
#include "error.h"

/*
 * Core engine entry point
 * This symbol MUST be global (not static)
 */
int img2pdf_run(const img2pdf_job_t *job)
{
    if (!job || job->image_count == 0 || !job->output_pdf)
        return ERR_INVALID_ARGUMENT;

    image_t *images = malloc(sizeof(image_t) * job->image_count);
    if (!images)
        return ERR_NO_MEMORY;

    for (size_t i = 0; i < job->image_count; i++)
    {
        if (load_jpeg(job->images[i], &images[i]) != 0)
        {
            for (size_t j = 0; j < i; j++)
                free_image(&images[j]);

            free(images);
            return ERR_IMAGE_LOAD;
        }
    }

    int rc = write_pdf_multi(
        job->output_pdf,
        job->images,
        images,
        job->image_count,
        job->title,
        job->author);

    for (size_t i = 0; i < job->image_count; i++)
        free_image(&images[i]);

    free(images);
    return rc;
}
