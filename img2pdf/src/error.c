// // img2pdf/src/error.c
// #include "error.h"

// /*
//  * Placeholder for future:
//  *  - error_to_string()
//  *  - logging hooks
//  *  - telemetry mapping
//  */

// #include "img2pdf/error.h"

// const char *img2pdf_strerror(int err)
// {
//     switch (err)
//     {
//     case IMG2PDF_OK:
//         return "Success";
//     case IMG2PDF_ERR_INVALID_ARGUMENT:
//         return "Invalid argument";
//     case IMG2PDF_ERR_NO_MEMORY:
//         return "Out of memory";
//     case IMG2PDF_ERR_IO:
//         return "I/O error";
//     case IMG2PDF_ERR_IMAGE_LOAD:
//         return "Image load failed";
//     case IMG2PDF_ERR_PDF_WRITE:
//         return "PDF write failed";
//     default:
//         return "Unknown error";
//     }
// }

#include "img2pdf/error.h"

const char *img2pdf_strerror(int err)
{
    switch (err)
    {
    case IMG2PDF_OK:
        return "No error";

    case IMG2PDF_ERR_INVALID_ARGUMENT:
        return "Invalid argument";

    case IMG2PDF_ERR_NO_MEMORY:
        return "Out of memory";

    case IMG2PDF_ERR_IO:
        return "I/O error";

    case IMG2PDF_ERR_IMAGE_LOAD:
        return "Image loading failed";

    case IMG2PDF_ERR_PDF_WRITE:
        return "PDF writing failed";

    case IMG2PDF_ERR_UNSUPPORTED_FORMAT:
        return "Unsupported image format";

    case IMG2PDF_ERR_INTERNAL:
        return "Internal error";

    default:
        return "Unknown error";
    }
}
