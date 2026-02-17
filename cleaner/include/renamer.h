// cleaner/include\renamer.h

// #ifndef RENAMER_H
// #define RENAMER_H

// #include <wchar.h>

// void build_timestamped_name(
//     const wchar_t *original_name,
//     wchar_t *output,
//     size_t size);

// #endif

#ifndef RENAMER_H
#define RENAMER_H

#include <wchar.h>

void renamer_init();
void build_timestamped_name(const wchar_t *original_name,
                            const wchar_t *extension,
                            wchar_t *output,
                            size_t size);

#endif
