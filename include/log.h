#ifndef LOG_H
#define LOG_H

#include <stdio.h>

typedef enum log_level_t
{
    LOG_LEVEL_DEBUG = 0,
    LOG_LEVEL_INFO = 1,
    LOG_LEVEL_WARN = 2,
    LOG_LEVEL_ERROR = 3
} log_level_t;

/**
 * @brief 设置日志输出级别。
 * @param level 新的日志级别。
 */
void log_set_level(log_level_t level);

/**
 * @brief 获取当前日志级别。
 * @return 当前日志级别。
 */
log_level_t log_get_level(void);

/**
 * @brief 配置日志输出流。
 * @param stream 目标输出文件指针；传入 NULL 时恢复默认标准错。
 */
void log_set_stream(FILE* stream);

/**
 * @brief 打印日志信息。
 * @param level 日志级别。
 * @param fmt 消息字符串格式。
 * @param ... 可变参数，与 printf 保持一致。
 */
void log_message(log_level_t level, const char* fmt, ...);

#endif
