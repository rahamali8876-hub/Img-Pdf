// cleaner/include/scanner.h

// #ifndef SCANNER_H
// #define SCANNER_H

// #include <windows.h>
// #include "threadpool.h"

// void scan_directory(ThreadPool *pool,
//                     const wchar_t *path,
//                     int recursive);

// #endif

#ifndef SCANNER_H
#define SCANNER_H

#include "threadpool.h"

void scan_directory(ThreadPool *pool,
                    const wchar_t *directory,
                    int recursive);

#endif
