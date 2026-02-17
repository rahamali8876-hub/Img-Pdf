// cleaner/include\threadpool.h

// #ifndef THREADPOOL_H
// #define THREADPOOL_H

// #include <windows.h>
// #include "processor.h"

// typedef struct Job
// {
//     wchar_t path[32767];
//     struct Job *next;
// } Job;

// typedef struct
// {
//     Job *head;
//     Job *tail;

//     HANDLE mutex;
//     HANDLE semaphore;

//     HANDLE *threads;
//     int thread_count;

//     ProcessorConfig processor_config;

//     int stop;
// } ThreadPool;

// void threadpool_init(ThreadPool *pool,
//                      const wchar_t *target_root,
//                      int thread_count,
//                      int dry_run);

// void threadpool_add_job(ThreadPool *pool,
//                         const wchar_t *path);

// void threadpool_destroy(ThreadPool *pool);

// #endif

#ifndef THREADPOOL_H
#define THREADPOOL_H

#include <windows.h>

#define MAX_PATH_LONG 32767

typedef struct Job
{
    wchar_t path[MAX_PATH_LONG];
    struct Job *next;
} Job;

typedef struct
{
    const wchar_t *target_root;
    int dry_run;
} ProcessorConfig;

typedef struct
{
    HANDLE *threads;
    int thread_count;

    HANDLE mutex;
    HANDLE semaphore;

    Job *head;
    Job *tail;
    int stop;

    ProcessorConfig config;
} ThreadPool;

void threadpool_init(ThreadPool *pool,
                     const wchar_t *target_root,
                     int thread_count,
                     int dry_run);

void threadpool_add_job(ThreadPool *pool, const wchar_t *path);

void threadpool_destroy(ThreadPool *pool);

#endif
