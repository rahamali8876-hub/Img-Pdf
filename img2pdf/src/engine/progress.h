// img2pdf/src/engine/progress.h

#ifndef IMG2PDF_PROGRESS_H
#define IMG2PDF_PROGRESS_H

#include "img2pdf/img2pdf.h"
#include "img2pdf/img2pdf_internal.h"

static inline void progress_emit(
    img2pdf_ctx_internal *ctx,
    img2pdf_phase_t phase,
    int current,
    int total,
    const char *message)
{
    if (ctx->progress_cb)
    {
        ctx->progress_cb(
            ctx->progress_user_data,
            phase,
            current,
            total,
            message);
    }
}

#endif
