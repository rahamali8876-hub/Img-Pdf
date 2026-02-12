// // // img2pdf/include/error.h
// #ifndef IMG2PDF_ERROR_H
// #define IMG2PDF_ERROR_H

// #ifdef __cplusplus
// extern "C"
// {
// #endif

//     /*
//      * Public error codes
//      * These values MUST NEVER change once released
//      */
//     typedef enum
//     {
//         IMG2PDF_OK = 0,

//         IMG2PDF_ERR_INVALID_ARGUMENT = -1,
//         IMG2PDF_ERR_NO_MEMORY = -2,
//         IMG2PDF_ERR_IO = -3,
//         IMG2PDF_ERR_IMAGE_LOAD = -4,
//         IMG2PDF_ERR_PDF_WRITE = -5,
//         IMG2PDF_ERR_INTERNAL = -100

//     } img2pdf_error_t;

//     /*
//      * Convert error code to human-readable string
//      * Returned pointer is owned by the engine (do not free)
//      */
//     const char *img2pdf_strerror(int err);

// #ifdef __cplusplus
// }
// #endif

// #endif /* IMG2PDF_ERROR_H */

// // #ifndef IMG2PDF_ERROR_H
// // #define IMG2PDF_ERROR_H

// // #ifdef __cplusplus
// // extern "C"
// // {
// // #endif

// //     typedef enum
// //     {
// //         IMG2PDF_OK = 0,

// //         IMG2PDF_ERR_INVALID_ARGUMENT = -1,
// //         IMG2PDF_ERR_NO_MEMORY = -2,
// //         IMG2PDF_ERR_IO = -3,
// //         IMG2PDF_ERR_IMAGE_LOAD = -4,
// //         IMG2PDF_ERR_PDF_WRITE = -5,
// //         IMG2PDF_ERR_INTERNAL = -6

// //     } img2pdf_error_t;

// //     /* Optional: convert error to human-readable string */
// //     const char *img2pdf_error_string(int err);

// // #ifdef __cplusplus
// // }
// // #endif

// // #endif /* IMG2PDF_ERROR_H */

#ifndef IMG2PDF_ERROR_H
#define IMG2PDF_ERROR_H

#ifdef __cplusplus
extern "C"
{
#endif

    /*
     * Public error codes
     * These values MUST NEVER change once released
     */
    typedef enum
    {
        IMG2PDF_OK = 0,

        IMG2PDF_ERR_INVALID_ARGUMENT = -1,
        IMG2PDF_ERR_NO_MEMORY = -2,
        IMG2PDF_ERR_IO = -3,
        IMG2PDF_ERR_IMAGE_LOAD = -4,
        IMG2PDF_ERR_PDF_WRITE = -5,
        IMG2PDF_ERR_UNSUPPORTED_FORMAT = -6, // ✅ ADD THIS
        IMG2PDF_ERR_INTERNAL = -100

    } img2pdf_error_t;

    /*
     * Convert error code to human-readable string
     * Returned pointer is owned by the engine (do not free)
     */
    const char *img2pdf_strerror(int err);

#ifdef __cplusplus
}
#endif

#endif /* IMG2PDF_ERROR_H */
