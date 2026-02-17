// cleaner/src/main.c

#include <windows.h>
#include <wchar.h>
#include <stdio.h>

#include "threadpool.h"
#include "scanner.h"
#include "metrics.h"
#include "renamer.h"

#define PATH_MAX_LEN 32767

// ===============================
// Forward Declarations
// ===============================

static void normalize_path(const wchar_t *in,
                           wchar_t *out,
                           size_t size);

static void make_long_path(const wchar_t *input,
                           wchar_t *output,
                           size_t size);

// ===============================
// Entry Point
// ===============================

int wmain(int argc, wchar_t *argv[])
{
    if (argc < 2)
    {
        wprintf(L"Usage: cleaner.exe <directory> [--recursive]\n");
        return 1;
    }

    wchar_t normalized[PATH_MAX_LEN];
    wchar_t target[PATH_MAX_LEN];

    normalize_path(argv[1], normalized, PATH_MAX_LEN);
    make_long_path(normalized, target, PATH_MAX_LEN);

    DWORD attr = GetFileAttributesW(target);
    if (attr == INVALID_FILE_ATTRIBUTES ||
        !(attr & FILE_ATTRIBUTE_DIRECTORY))
    {
        wprintf(L"[ERROR] Invalid directory: %ls\n", target);
        return 1;
    }

    int recursive = 0;
    for (int i = 2; i < argc; i++)
    {
        if (_wcsicmp(argv[i], L"--recursive") == 0)
            recursive = 1;
    }

    ThreadPool pool;

    metrics_init();
    renamer_init();
    // threadpool_init(&pool, target, 4, 0);

    SYSTEM_INFO sysinfo;
    GetSystemInfo(&sysinfo);

    int threads = sysinfo.dwNumberOfProcessors * 2;

    threadpool_init(&pool, target, threads, 0);

    wprintf(L"[INFO] Scanning: %ls\n", target);

    scan_directory(&pool, target, recursive);

    threadpool_destroy(&pool);

    metrics_print();

    return 0;
}

// ===============================
// Path Utilities
// ===============================

static void normalize_path(const wchar_t *in,
                           wchar_t *out,
                           size_t size)
{
    wcsncpy(out, in, size - 1);
    out[size - 1] = L'\0';

    for (wchar_t *p = out; *p; ++p)
    {
        if (*p == L'/')
            *p = L'\\';
    }

    size_t len = wcslen(out);

    // Remove trailing slash except root like C:
    if (len > 3 && out[len - 1] == L'\\')
        out[len - 1] = L'\0';
}

static void make_long_path(const wchar_t *input,
                           wchar_t *output,
                           size_t size)
{
    // Already long-path prefixed
    if (wcsncmp(input, L"\\\\?\\", 4) == 0)
    {
        wcsncpy(output, input, size - 1);
        output[size - 1] = L'\0';
        return;
    }

    swprintf(output, size, L"\\\\?\\%ls", input);
}

// 🏁 Next Possible Evolution

// If you want to go even further:

// Threadpool dynamic sizing

// Work-stealing queue

// IO batching

// Atomic journaling

// Rollback on failure

// Structured logging

// File hash duplicate detection

// SIMD filename parsing

// That’s senior systems territory.

// // https://pinkclips.mobi/download/video/66e356ff6021d/lovers-enjoying-each-other-at-sunset
// // https://pinkclips.mobi/download/video/6836a19249c06/slow-real-and-full-of-love-%E2%80%94-husband-and-wife-making-love

// i am  building the same architecture used in:

// Backup systems

// Antivirus quarantine engines

// Media organizers

// Digital forensics pipelines