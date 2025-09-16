#include "log.h"

#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static log_level_t g_current_level = LOG_LEVEL_DEBUG;
static FILE* g_current_stream = NULL;

static int log_level_is_valid(log_level_t level)
{
    return level >= LOG_LEVEL_DEBUG && level <= LOG_LEVEL_ERROR;
}

static const char* log_level_to_text(log_level_t level)
{
    switch (level)
    {
    case LOG_LEVEL_DEBUG:
        return "DEBUG";
    case LOG_LEVEL_INFO:
        return "INFO";
    case LOG_LEVEL_WARN:
        return "WARN";
    case LOG_LEVEL_ERROR:
        return "ERROR";
    default:
        return "UNKNOWN";
    }
}

static int log_should_print(log_level_t level) { return level >= g_current_level; }

static void log_ensure_stream(void)
{
    if (g_current_stream == NULL)
    {
        g_current_stream = stderr;
    }
}

static void log_format_timestamp(char* buffer, size_t size)
{
    time_t now = time(NULL);
    struct tm tm_info;
#if defined(_WIN32)
    localtime_s(&tm_info, &now);
#else
    localtime_r(&now, &tm_info);
#endif
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", &tm_info);
}

void log_set_level(log_level_t level)
{
    if (!log_level_is_valid(level))
    {
        return;
    }

    g_current_level = level;
}

log_level_t log_get_level(void) { return g_current_level; }

void log_set_stream(FILE* stream) { g_current_stream = stream; }

void log_message(log_level_t level, const char* fmt, ...)
{
    if (!log_level_is_valid(level) || fmt == NULL)
    {
        return;
    }

    log_ensure_stream();
    if (!log_should_print(level) || g_current_stream == NULL)
    {
        return;
    }

    char timestamp[32];
    log_format_timestamp(timestamp, sizeof(timestamp));

    fprintf(g_current_stream, "[%s] [%s] ", timestamp, log_level_to_text(level));

    va_list args;
    va_start(args, fmt);
    vfprintf(g_current_stream, fmt, args);
    va_end(args);

    fputc('\n', g_current_stream);
    fflush(g_current_stream);
}
