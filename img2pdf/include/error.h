// img2pdf/include/error.h

#ifndef ERROR_H
#define ERROR_H

typedef enum
{
    ERR_OK = 0,

    /* Generic */
    ERR_INVALID_ARGUMENT = -1,
    ERR_NO_MEMORY = -2,

    /* Image */
    ERR_IMAGE_LOAD = -10,
    ERR_JPEG_DECODE = -11,

    /* PDF */
    ERR_PDF_WRITE = -20,

    /* IO */
    ERR_IO = -30

} error_t;

#endif
