#ifndef TIFF_LOADER_H
#define TIFF_LOADER_H
#include "internal/image_types.h"

int load_tiff(const char *path, image_t *out);
#endif
