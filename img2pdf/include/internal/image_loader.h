// img2pdf/include/internal/image_loader.h */

// int load_image(const char *path, image_t *out);

// #ifndef IMG2PDF_IMAGE_LOADER_H
// #define IMG2PDF_IMAGE_LOADER_H

// #include "internal/image_types.h"

// int load_image(const char *path, image_t *out);

// #endif

#ifndef IMG2PDF_IMAGE_LOADER_H
#define IMG2PDF_IMAGE_LOADER_H

#include "internal/image_types.h"

/*
 * Generic image loader dispatcher.
 * Decides format and calls appropriate backend (JPEG, PNG, etc).
 */
int load_image(const char *path, image_t *out);

#endif /* IMG2PDF_IMAGE_LOADER_H */
