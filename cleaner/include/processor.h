// cleaner/include\processor.h

// #ifndef PROCESSOR_H
// #define PROCESSOR_H

// #include <wchar.h>
// #include <stdbool.h>

// typedef struct
// {
//     const wchar_t *target_root;
//     bool dry_run;
// } ProcessorConfig;

// void process_file(const wchar_t *full_path, ProcessorConfig *config);

// #endif

#ifndef PROCESSOR_H
#define PROCESSOR_H

#include "threadpool.h"

void process_file(const wchar_t *path,
                  ProcessorConfig *config);

#endif
