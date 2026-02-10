
#ifndef PDF_WRITER_H
#define PDF_WRITER_H

#include "jpeg_loader.h"

int write_pdf_multi(const char *out_path,
                    const char **jpeg_paths,
                    image_t *images,
                    int image_count,
                    const char *title,
                    const char *author);

#endif
