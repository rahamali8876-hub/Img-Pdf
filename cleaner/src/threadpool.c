// // cleaner/src/threadpool.c

// #include <windows.h>
// #include <stdlib.h>
// #include <wchar.h>
// #include "threadpool.h"
// #include "processor.h"

// #define MAX_PATH_LONG 32767

// static DWORD WINAPI worker_thread(LPVOID arg)
// {
//     ThreadPool *pool = (ThreadPool *)arg;

//     while (1)
//     {
//         WaitForSingleObject(pool->semaphore, INFINITE);

//         WaitForSingleObject(pool->mutex, INFINITE);

//         Job *job = pool->head;

//         if (job)
//         {
//             pool->head = job->next;
//             if (!pool->head)
//                 pool->tail = NULL;
//         }

//         int should_exit = (pool->stop && job == NULL);

//         ReleaseMutex(pool->mutex);

//         if (job)
//         {
//             process_file(job->path, &pool->processor_config);
//             free(job);
//         }
//         else if (should_exit)
//         {
//             break;
//         }
//     }

//     return 0;
// }

// void threadpool_init(ThreadPool *pool,
//                      const wchar_t *target_root,
//                      int thread_count,
//                      int dry_run)
// {
//     pool->head = NULL;
//     pool->tail = NULL;
//     pool->stop = 0;

//     pool->mutex = CreateMutex(NULL, FALSE, NULL);
//     pool->semaphore = CreateSemaphore(NULL, 0, 32767, NULL);

//     pool->thread_count = thread_count;
//     pool->threads = (HANDLE *)malloc(sizeof(HANDLE) * thread_count);

//     pool->processor_config.target_root = target_root;
//     pool->processor_config.dry_run = dry_run;

//     for (int i = 0; i < thread_count; i++)
//     {
//         pool->threads[i] = CreateThread(NULL, 0, worker_thread, pool, 0, NULL);
//     }
// }

// void threadpool_add_job(ThreadPool *pool, const wchar_t *path)
// {
//     Job *job = (Job *)malloc(sizeof(Job));
//     if (!job)
//         return;

//     wcsncpy(job->path, path, MAX_PATH_LONG - 1);
//     job->path[MAX_PATH_LONG - 1] = L'\0';
//     job->next = NULL;

//     WaitForSingleObject(pool->mutex, INFINITE);

//     if (pool->tail)
//         pool->tail->next = job;
//     else
//         pool->head = job;

//     pool->tail = job;

//     ReleaseMutex(pool->mutex);

//     ReleaseSemaphore(pool->semaphore, 1, NULL);
// }

// void threadpool_destroy(ThreadPool *pool)
// {
//     // Signal stop
//     WaitForSingleObject(pool->mutex, INFINITE);
//     pool->stop = 1;
//     ReleaseMutex(pool->mutex);

//     // Wake all workers
//     for (int i = 0; i < pool->thread_count; i++)
//         ReleaseSemaphore(pool->semaphore, 1, NULL);

//     WaitForMultipleObjects(pool->thread_count,
//                            pool->threads,
//                            TRUE,
//                            INFINITE);

//     for (int i = 0; i < pool->thread_count; i++)
//         CloseHandle(pool->threads[i]);

//     free(pool->threads);

//     CloseHandle(pool->mutex);
//     CloseHandle(pool->semaphore);
// }

#include <windows.h>
#include <stdlib.h>

#include "threadpool.h"
#include "processor.h"

static DWORD WINAPI worker(LPVOID arg)
{
    ThreadPool *pool = (ThreadPool *)arg;

    while (1)
    {
        WaitForSingleObject(pool->semaphore, INFINITE);

        WaitForSingleObject(pool->mutex, INFINITE);

        Job *job = pool->head;
        if (job)
        {
            pool->head = job->next;
            if (!pool->head)
                pool->tail = NULL;
        }

        int should_exit = (pool->stop && job == NULL);

        ReleaseMutex(pool->mutex);

        if (job)
        {
            process_file(job->path, &pool->config);
            free(job);
        }
        else if (should_exit)
        {
            break;
        }
    }

    return 0;
}

void threadpool_init(ThreadPool *pool,
                     const wchar_t *target_root,
                     int thread_count,
                     int dry_run)
{
    pool->head = NULL;
    pool->tail = NULL;
    pool->stop = 0;

    pool->thread_count = thread_count;
    pool->threads = malloc(sizeof(HANDLE) * thread_count);

    pool->mutex = CreateMutex(NULL, FALSE, NULL);
    pool->semaphore = CreateSemaphore(NULL, 0, 32767, NULL);

    pool->config.target_root = target_root;
    pool->config.dry_run = dry_run;

    for (int i = 0; i < thread_count; i++)
        pool->threads[i] =
            CreateThread(NULL, 0, worker, pool, 0, NULL);
}

void threadpool_add_job(ThreadPool *pool,
                        const wchar_t *path)
{
    Job *job = malloc(sizeof(Job));
    wcsncpy(job->path, path, MAX_PATH_LONG - 1);
    job->path[MAX_PATH_LONG - 1] = L'\0';
    job->next = NULL;

    WaitForSingleObject(pool->mutex, INFINITE);

    if (pool->tail)
        pool->tail->next = job;
    else
        pool->head = job;

    pool->tail = job;

    ReleaseMutex(pool->mutex);
    ReleaseSemaphore(pool->semaphore, 1, NULL);
}

void threadpool_destroy(ThreadPool *pool)
{
    WaitForSingleObject(pool->mutex, INFINITE);
    pool->stop = 1;
    ReleaseMutex(pool->mutex);

    for (int i = 0; i < pool->thread_count; i++)
        ReleaseSemaphore(pool->semaphore, 1, NULL);

    WaitForMultipleObjects(pool->thread_count,
                           pool->threads,
                           TRUE,
                           INFINITE);

    for (int i = 0; i < pool->thread_count; i++)
        CloseHandle(pool->threads[i]);

    free(pool->threads);

    CloseHandle(pool->mutex);
    CloseHandle(pool->semaphore);
}
