// cleaner/include\metrics.h

// #ifndef METRICS_H
// #define METRICS_H

// // Initialize metrics system
// void metrics_init();

// // Increment file count without logging file name
// void metrics_increment();

// // Increment file count and log processed file in real-time (Unicode safe)
// void metrics_increment_file(const wchar_t *file_path);

// // Print aggregate metrics at the end
// void metrics_print();

// // Cleanup metrics resources
// void metrics_close();

// #endif

#ifndef METRICS_H
#define METRICS_H

void metrics_init();
void metrics_increment();
void metrics_print();

#endif
