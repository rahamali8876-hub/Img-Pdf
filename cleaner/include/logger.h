// cleaner/include\logger.h

#ifndef LOGGER_H
#define LOGGER_H

#include <wchar.h>

void logger_init(const wchar_t *log_path);
void logger_log(const wchar_t *message);
void logger_close();

#endif
