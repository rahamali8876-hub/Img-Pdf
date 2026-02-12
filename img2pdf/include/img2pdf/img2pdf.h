// img2pdf/include/img2pdf.h

#ifndef IMG2PDF_H
#define IMG2PDF_H

#include <stddef.h>
#include "img2pdf/error.h"

/* ------------------------------------------
 * DLL export handling
 * ------------------------------------------ */
#if defined(_WIN32)
#if defined(IMG2PDF_BUILD_DLL)
#define IMG2PDF_API __declspec(dllexport)
#else
#define IMG2PDF_API __declspec(dllimport)
#endif
#else
#define IMG2PDF_API __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C"
{
#endif

    /* ------------------------------------------
     * Opaque engine context (ABI-safe)
     * ------------------------------------------ */
    typedef struct img2pdf_ctx img2pdf_ctx;

    /* ------------------------------------------
     * Progress reporting (ABI-stable)
     * ------------------------------------------ */
    typedef enum
    {
        IMG2PDF_PHASE_IDLE = 0,
        IMG2PDF_PHASE_LOADING_IMAGES,
        IMG2PDF_PHASE_WRITING_PDF,
        IMG2PDF_PHASE_DONE
    } img2pdf_phase_t;

    typedef void (*img2pdf_progress_cb)(
        void *user_data,
        img2pdf_phase_t phase,
        int current,
        int total,
        const char *message);

    /* ------------------------------------------
     * Engine lifecycle
     * ------------------------------------------ */
    IMG2PDF_API img2pdf_ctx *img2pdf_create(void);
    IMG2PDF_API void img2pdf_destroy(img2pdf_ctx *ctx);
    IMG2PDF_API void img2pdf_reset(img2pdf_ctx *ctx);

    /* ------------------------------------------
     * Engine configuration
     * ------------------------------------------ */
    IMG2PDF_API int img2pdf_add_image(
        img2pdf_ctx *ctx,
        const char *image_path);

    IMG2PDF_API int img2pdf_set_title(
        img2pdf_ctx *ctx,
        const char *title);

    IMG2PDF_API int img2pdf_set_author(
        img2pdf_ctx *ctx,
        const char *author);

    IMG2PDF_API void img2pdf_set_progress_callback(
        img2pdf_ctx *ctx,
        img2pdf_progress_cb cb,
        void *user_data);

    /* ------------------------------------------
     * Execution
     * ------------------------------------------ */
    IMG2PDF_API int img2pdf_write(
        img2pdf_ctx *ctx,
        const char *output_pdf_path);

#ifdef __cplusplus
}
#endif

#endif /* IMG2PDF_H */
