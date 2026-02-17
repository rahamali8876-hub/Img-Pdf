// cleaner/src/logger.c

#include <windows.h>
#include <wchar.h>
#include <stdbool.h>
#include "logger.h"

static HANDLE log_handle = NULL;
static HANDLE log_mutex = NULL;
static bool bom_written = false;

void logger_init(const wchar_t *log_path)
{
    log_mutex = CreateMutex(NULL, FALSE, NULL);
    log_handle = CreateFileW(
        log_path,
        FILE_APPEND_DATA,
        FILE_SHARE_READ,
        NULL,
        OPEN_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,
        NULL);

    if (!log_handle || log_handle == INVALID_HANDLE_VALUE)
    {
        log_handle = NULL;
        return;
    }

    DWORD file_size_high = 0;
    DWORD file_size_low = GetFileSize(log_handle, &file_size_high);
    if (file_size_low == 0 && file_size_high == 0)
    {
        WORD bom = 0xFEFF;
        DWORD written;
        SetFilePointer(log_handle, 0, NULL, FILE_BEGIN);
        WriteFile(log_handle, &bom, sizeof(bom), &written, NULL);
        bom_written = true;
    }
    else
    {
        SetFilePointer(log_handle, 0, NULL, FILE_END);
    }
}

void logger_log(const wchar_t *message)
{
    if (!log_handle)
        return;
    WaitForSingleObject(log_mutex, INFINITE);

    DWORD written;
    WriteFile(log_handle, message, (DWORD)(wcslen(message) * sizeof(wchar_t)), &written, NULL);

    const wchar_t newline[] = L"\r\n";
    WriteFile(log_handle, newline, sizeof(newline) - sizeof(wchar_t), &written, NULL);

    ReleaseMutex(log_mutex);
}

void logger_close()
{
    if (log_handle)
        CloseHandle(log_handle);
    if (log_mutex)
        CloseHandle(log_mutex);

    log_handle = NULL;
    log_mutex = NULL;
}
