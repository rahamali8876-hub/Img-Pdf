// img2pdf/src/internal/image_loader.c */

#include <string.h>
#include "internal/image_loader.h"
#include "internal/jpeg_loader.h"
#include "internal/png_loader.h"
#include "internal/webp_loader.h"
#include "internal/tiff_loader.h"

static int has_ext(const char *path, const char *ext)
{
    const char *dot = strrchr(path, '.');
    if (!dot)
        return 0;
    return strcasecmp(dot, ext) == 0;
}

int image_load(const char *path, image_t *out)
{
    if (has_ext(path, ".jpg") || has_ext(path, ".jpeg"))
        return load_jpeg(path, out);

    if (has_ext(path, ".png"))
        return load_png(path, out);

    if (has_ext(path, ".webp"))
        return load_webp(path, out);

    if (has_ext(path, ".tif") || has_ext(path, ".tiff"))
        return load_tiff(path, out);

    return -1;
}

// #include <string.h>
// #include <ctype.h>
// #include "internal/png_loader.h"
// #include "internal/image_loader.h"
// #include "internal/jpeg_loader.h"
// #include "img2pdf/error.h"

// /*
//  * Case-insensitive string ends-with check
//  * Internal utility (not part of public API)
//  */
// static int ends_with(const char *str, const char *suffix)
// {
//     if (!str || !suffix)
//         return 0;

//     size_t str_len = strlen(str);
//     size_t suffix_len = strlen(suffix);

//     if (suffix_len > str_len)
//         return 0;

//     const char *str_end = str + str_len - suffix_len;

//     while (*suffix)
//     {
//         if (tolower((unsigned char)*str_end) !=
//             tolower((unsigned char)*suffix))
//             return 0;

//         str_end++;
//         suffix++;
//     }

//     return 1;
// }

// int load_image(const char *path, image_t *out)
// {
//     if (!path || !out)
//         return IMG2PDF_ERR_INVALID_ARGUMENT;

//     /* JPEG support */

//     if (ends_with(path, ".jpg") || ends_with(path, ".jpeg"))
//         return load_jpeg(path, out);

//     if (ends_with(path, ".png"))
//         return load_png(path, out);

//     /*
//      * PNG support will be added later
//      * if (ends_with(path, ".png"))
//      *     return load_png(path, out);
//      */

//     return IMG2PDF_ERR_UNSUPPORTED_FORMAT;
// }

// void free_image(image_t *img)
// {
//     if (!img)
//         return;

//     free(img->data);
//     img->data = NULL;
//     img->size = 0;
//     img->width = 0;
//     img->height = 0;
//     img->channels = 0;
// }
