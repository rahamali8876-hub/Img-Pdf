// cleaner/src/processor.c

// #include <windows.h>
// #include <wchar.h>
// #include <stdio.h>

// #include "processor.h"
// #include "organizer.h"
// #include "metrics.h"

// #define MAX_PATH_LONG 32767
// #define MAX_EXTENSIONS 128

// typedef struct
// {
//     wchar_t extension[64];
//     LONG64 counter;
// } ExtensionCounter;

// static ExtensionCounter counters[MAX_EXTENSIONS];
// static int counter_count = 0;
// static CRITICAL_SECTION counter_lock;

// static const wchar_t *extract_filename(const wchar_t *path)
// {
//     const wchar_t *slash = wcsrchr(path, L'\\');
//     return slash ? slash + 1 : path;
// }

// static LONG64 get_next_number(const wchar_t *ext)
// {
//     EnterCriticalSection(&counter_lock);

//     for (int i = 0; i < counter_count; i++)
//     {
//         if (_wcsicmp(counters[i].extension, ext) == 0)
//         {
//             LONG64 value = ++counters[i].counter;
//             LeaveCriticalSection(&counter_lock);
//             return value;
//         }
//     }

//     // New extension
//     wcscpy(counters[counter_count].extension, ext);
//     counters[counter_count].counter = 1;

//     counter_count++;

//     LeaveCriticalSection(&counter_lock);

//     return 1;
// }

// static void ensure_directory_exists(const wchar_t *path)
// {
//     DWORD attr = GetFileAttributesW(path);

//     if (attr == INVALID_FILE_ATTRIBUTES)
//         CreateDirectoryW(path, NULL);
// }

// void process_file(const wchar_t *full_path,
//                   ProcessorConfig *config)
// {
//     static int initialized = 0;

//     if (!initialized)
//     {
//         InitializeCriticalSection(&counter_lock);
//         initialized = 1;
//     }

//     const wchar_t *filename = extract_filename(full_path);
//     const wchar_t *ext = get_extension_folder(filename);

//     // Build folder name like "jpg_images"
//     wchar_t folder_name[128];
//     swprintf(folder_name, 128, L"%ls_images", ext);

//     wchar_t folder_path[MAX_PATH_LONG];
//     swprintf(folder_path,
//              MAX_PATH_LONG,
//              L"%ls\\%ls",
//              config->target_root,
//              folder_name);

//     ensure_directory_exists(folder_path);

//     // Extract original base name (without extension)
//     const wchar_t *dot = wcsrchr(filename, L'.');

//     wchar_t base[512];

//     if (dot)
//     {
//         wcsncpy(base, filename, dot - filename);
//         base[dot - filename] = L'\0';
//     }
//     else
//     {
//         wcscpy(base, filename);
//     }

//     // Get current local time
//     SYSTEMTIME st;
//     GetLocalTime(&st);

//     wchar_t datetime[64];
//     swprintf(datetime,
//              64,
//              L"%04d-%02d-%02d_%02d-%02d-%02d",
//              st.wYear,
//              st.wMonth,
//              st.wDay,
//              st.wHour,
//              st.wMinute,
//              st.wSecond);

//     // Per-extension counter (for same-second collisions)
//     LONG64 number = get_next_number(ext);

//     wchar_t final_path[MAX_PATH_LONG];
//     swprintf(final_path,
//              MAX_PATH_LONG,
//              L"%ls\\%ls_%ls_%lld.%ls",
//              folder_path,
//              base,
//              datetime,
//              number,
//              ext);

//     if (!config->dry_run)
//     {
//         if (MoveFileExW(full_path,
//                         final_path,
//                         MOVEFILE_COPY_ALLOWED))
//         {
//             metrics_increment();
//         }
//     }
//     else
//     {
//         metrics_increment();
//     }
// }

#include <windows.h>
#include <wchar.h>
#include <stdio.h>

#include "processor.h"
#include "organizer.h"
#include "renamer.h"
#include "metrics.h"

#define MAX_PATH_LONG 32767

static const wchar_t *extract_filename(const wchar_t *path)
{
    const wchar_t *slash = wcsrchr(path, L'\\');
    return slash ? slash + 1 : path;
}

static void ensure_directory_exists(const wchar_t *path)
{
    DWORD attr = GetFileAttributesW(path);

    if (attr == INVALID_FILE_ATTRIBUTES)
        CreateDirectoryW(path, NULL);
}

void process_file(const wchar_t *full_path,
                  ProcessorConfig *config)
{
    const wchar_t *filename = extract_filename(full_path);
    const wchar_t *ext = get_extension_folder(filename);

    wchar_t folder_name[128];
    swprintf(folder_name, 128, L"%ls_images", ext);

    wchar_t folder_path[MAX_PATH_LONG];
    swprintf(folder_path,
             MAX_PATH_LONG,
             L"%ls\\%ls",
             config->target_root,
             folder_name);

    ensure_directory_exists(folder_path);

    wchar_t new_name[1024];

    build_timestamped_name(filename,
                           ext,
                           new_name,
                           1024);

    wchar_t final_path[MAX_PATH_LONG];
    swprintf(final_path,
             MAX_PATH_LONG,
             L"%ls\\%ls",
             folder_path,
             new_name);

    if (!config->dry_run)
    {
        if (MoveFileExW(full_path,
                        final_path,
                        MOVEFILE_COPY_ALLOWED))
        {
            metrics_increment();
        }
    }
    else
    {
        metrics_increment();
    }
}
