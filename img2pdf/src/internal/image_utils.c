#include <stdlib.h>
#include "internal/image_utils.h"

void free_image(image_t *img)
{
    if (!img)
        return;

    free(img->data);
    img->data = NULL;

    free(img->alpha);
    img->alpha = NULL;

    img->size = 0;
    img->width = 0;
    img->height = 0;
    img->channels = 0;
}
