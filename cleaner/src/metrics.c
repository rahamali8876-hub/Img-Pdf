// cleaner/src/metrics.c

// #include <windows.h>
// #include <stdio.h>
// #include <wchar.h>
// #include <time.h>
// #include "logger.h"

// static LONG file_counter = 0;
// static LARGE_INTEGER start_time;
// static LARGE_INTEGER freq;

// // Mutex to protect logging metrics
// static HANDLE metrics_mutex = NULL;

// // Initialize metrics
// void metrics_init()
// {
//     QueryPerformanceFrequency(&freq);
//     QueryPerformanceCounter(&start_time);

//     if (!metrics_mutex)
//         metrics_mutex = CreateMutex(NULL, FALSE, NULL);
// }

// // Increment file count without logging
// void metrics_increment()
// {
//     InterlockedIncrement(&file_counter);
// }

// // Increment file count and log processed file in real-time
// void metrics_increment_file(const wchar_t *file_path)
// {
//     InterlockedIncrement(&file_counter);

//     if (!file_path)
//         return;

//     WaitForSingleObject(metrics_mutex, INFINITE);

//     // Get timestamp
//     SYSTEMTIME st;
//     GetLocalTime(&st);

//     wchar_t timestamp[64];
//     swprintf(timestamp, 64, L"%04d-%02d-%02d %02d:%02d:%02d",
//              st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);

//     wchar_t log_line[2048];
//     swprintf(log_line, 2048, L"[METRICS] %ls - Processed file: %ls", timestamp, file_path);

//     logger_log(log_line);

//     // Also print to console in real-time
//     wprintf(L"%ls\n", log_line);

//     ReleaseMutex(metrics_mutex);
// }

// // Print aggregate metrics at the end
// void metrics_print()
// {
//     LARGE_INTEGER now;
//     QueryPerformanceCounter(&now);

//     double elapsed = (double)(now.QuadPart - start_time.QuadPart) / freq.QuadPart;

//     wprintf(L"Processed: %ld files in %.2f sec (%.2f files/sec)\n",
//             file_counter, elapsed, file_counter / elapsed);
// }

// // Cleanup metrics
// void metrics_close()
// {
//     if (metrics_mutex)
//     {
//         CloseHandle(metrics_mutex);
//         metrics_mutex = NULL;
//     }
// }

#include <windows.h>
#include <stdio.h>

static LARGE_INTEGER start_time;
static LARGE_INTEGER freq;
static long long file_count = 0;

void metrics_init()
{
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&start_time);
    file_count = 0;
}

void metrics_increment()
{
    InterlockedIncrement64(&file_count);
}

void metrics_print()
{
    LARGE_INTEGER end;
    QueryPerformanceCounter(&end);

    double seconds =
        (double)(end.QuadPart - start_time.QuadPart) /
        freq.QuadPart;

    double rate = seconds > 0 ? file_count / seconds : 0;

    wprintf(L"\nProcessed: %lld files in %.2f sec (%.2f files/sec)\n",
            file_count,
            seconds,
            rate);
}
