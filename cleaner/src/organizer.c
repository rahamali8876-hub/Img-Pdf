// cleaner/src/organizer.c

#include <wchar.h>
#include <wctype.h>

#include "organizer.h"

static void to_lowercase(const wchar_t *src,
                         wchar_t *dest,
                         size_t size)
{
    size_t i;
    for (i = 0; src[i] && i < size - 1; i++)
        dest[i] = towlower(src[i]);

    dest[i] = L'\0';
}

const wchar_t *get_extension_folder(const wchar_t *filename)
{
    static wchar_t lower_ext[64];

    const wchar_t *dot = wcsrchr(filename, L'.');

    if (!dot || dot == filename)
        return L"no_extension";

    to_lowercase(dot + 1, lower_ext, 64);

    return lower_ext;
}
