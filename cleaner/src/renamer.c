// cleaner/src/renammer.c

// #include <windows.h>
// #include <wchar.h>
// #include <stdio.h>

// void build_timestamped_name(const wchar_t *original_name,
//                             wchar_t *output,
//                             size_t size)
// {
//     SYSTEMTIME st;
//     GetLocalTime(&st);

//     const wchar_t *ext = wcsrchr(original_name, L'.');
//     if (!ext)
//         ext = L"";

//     static int counter = 1;

//     _snwprintf(output, size,
//                L"%d_%02d_%02d_%04d_%02d-%02d%s",
//                counter++,
//                st.wDay,
//                st.wMonth,
//                st.wYear,
//                st.wHour,
//                st.wMinute,
//                ext);
// }

#include <windows.h>
#include <wchar.h>
#include <stdio.h>

#include "renamer.h"

#define MAX_EXTENSIONS 128

typedef struct
{
    wchar_t extension[64];
    LONG64 counter;
} ExtensionCounter;

static ExtensionCounter counters[MAX_EXTENSIONS];
static int counter_count = 0;
static CRITICAL_SECTION counter_lock;

void renamer_init()
{
    InitializeCriticalSection(&counter_lock);
}

static LONG64 get_next_number(const wchar_t *ext)
{
    EnterCriticalSection(&counter_lock);

    for (int i = 0; i < counter_count; i++)
    {
        if (_wcsicmp(counters[i].extension, ext) == 0)
        {
            LONG64 value = ++counters[i].counter;
            LeaveCriticalSection(&counter_lock);
            return value;
        }
    }

    wcscpy(counters[counter_count].extension, ext);
    counters[counter_count].counter = 1;
    counter_count++;

    LeaveCriticalSection(&counter_lock);

    return 1;
}

void build_timestamped_name(const wchar_t *original_name,
                            const wchar_t *extension,
                            wchar_t *output,
                            size_t size)
{
    const wchar_t *dot = wcsrchr(original_name, L'.');

    wchar_t base[512];

    if (dot)
    {
        wcsncpy(base, original_name, dot - original_name);
        base[dot - original_name] = L'\0';
    }
    else
    {
        wcscpy(base, original_name);
    }

    SYSTEMTIME st;
    GetLocalTime(&st);

    wchar_t datetime[64];
    swprintf(datetime,
             64,
             L"%04d-%02d-%02d_%02d-%02d-%02d",
             st.wYear,
             st.wMonth,
             st.wDay,
             st.wHour,
             st.wMinute,
             st.wSecond);

    LONG64 number = get_next_number(extension);

    swprintf(output,
             size,
             L"%ls_%ls_%lld.%ls",
             base,
             datetime,
             number,
             extension);
}
