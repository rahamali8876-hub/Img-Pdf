// // cleaner/src/scanner.c

// #include <windows.h>
// #include <wchar.h>
// #include <stdio.h>
// #include "threadpool.h"

// #define MAX_PATH_LONG 32767

// void scan_directory(ThreadPool *pool, const wchar_t *path, int recursive)
// {
//     wchar_t search_path[MAX_PATH_LONG];
//     WIN32_FIND_DATAW findData;

//     swprintf(search_path, MAX_PATH_LONG, L"%s\\*", path);
//     // wprintf(L"[DEBUG] Scanning directory: %s\n", path);
//     wprintf(L"[DEBUG] Scanning directory: %ls\n", path);

//     HANDLE hFind = FindFirstFileW(search_path, &findData);
//     if (hFind == INVALID_HANDLE_VALUE)
//     {
//         DWORD err = GetLastError();
//         // wprintf(L"[DEBUG] Failed to open directory: %s, error code: %lu\n", path, err);
//         wprintf(L"[DEBUG] Failed to open directory: %ls, error code: %lu\n", path, err);
//         return;
//     }

//     do
//     {
//         if (wcscmp(findData.cFileName, L".") == 0 ||
//             wcscmp(findData.cFileName, L"..") == 0)
//             continue;

//         wchar_t full_path[MAX_PATH_LONG];
//         swprintf(full_path, MAX_PATH_LONG, L"%s\\%s", path, findData.cFileName);

//         if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
//         {
//             // wprintf(L"[DEBUG] Directory found: %s\n", full_path);
//             wprintf(L"[DEBUG] Directory found: %ls\n", full_path);
//             if (recursive)
//                 scan_directory(pool, full_path, recursive);
//         }
//         else
//         {
//             // wprintf(L"[DEBUG] File found: %s\n", full_path);
//             wprintf(L"[DEBUG] File found: %ls\n", full_path);
//             threadpool_add_job(pool, full_path);
//         }

//     } while (FindNextFileW(hFind, &findData));

//     DWORD err = GetLastError();
//     if (err != ERROR_NO_MORE_FILES)
//         wprintf(L"[DEBUG] FindNextFileW error: %lu\n", err);

//     FindClose(hFind);
// }

#include <windows.h>
#include <wchar.h>
#include <stdio.h>

#include "scanner.h"

void scan_directory(ThreadPool *pool,
                    const wchar_t *directory,
                    int recursive)
{
    wchar_t search_path[MAX_PATH_LONG];

    // CRITICAL FIX: ensure backslash before *
    swprintf(search_path,
             MAX_PATH_LONG,
             L"%ls\\*",
             directory);

    WIN32_FIND_DATAW find_data;
    HANDLE hFind = FindFirstFileW(search_path, &find_data);

    if (hFind == INVALID_HANDLE_VALUE)
    {
        wprintf(L"[DEBUG] Failed to open directory: %ls (err=%lu)\n",
                directory,
                GetLastError());
        return;
    }

    do
    {
        if (wcscmp(find_data.cFileName, L".") == 0 ||
            wcscmp(find_data.cFileName, L"..") == 0)
            continue;

        wchar_t full_path[MAX_PATH_LONG];
        swprintf(full_path,
                 MAX_PATH_LONG,
                 L"%ls\\%ls",
                 directory,
                 find_data.cFileName);

        if (find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
        {
            if (recursive)
                scan_directory(pool, full_path, recursive);
        }
        else
        {
            threadpool_add_job(pool, full_path);
        }

    } while (FindNextFileW(hFind, &find_data));

    FindClose(hFind);
}
