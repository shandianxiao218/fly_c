/**
 * @file log.h
 * @brief 简单日志接口（级别、输出流、格式化输出）。
 */
#ifndef LOG_H
#define LOG_H

#include <stdio.h>

/**
 * @brief 日志级别。
 */
typedef enum log_level_t
{
    LOG_LEVEL_DEBUG = 0, /**< 调试信息，最详细 */
    LOG_LEVEL_INFO = 1,  /**< 常规信息 */
    LOG_LEVEL_WARN = 2,  /**< 警告，不影响流程 */
    LOG_LEVEL_ERROR = 3  /**< 错误，流程受影响 */
} log_level_t;

/**
 * @brief 设置全局日志级别。
 * @param level 新的日志级别。
 */
void log_set_level(log_level_t level);

/**
 * @brief 获取当前全局日志级别。
 * @return 当前日志级别。
 */
log_level_t log_get_level(void);

/**
 * @brief 设置日志输出流。
 * @param stream 目标文件流；传入 NULL 恢复为默认标准输出。
 */
void log_set_stream(FILE* stream);

/**
 * @brief 打印一条日志信息（printf 风格）。
 * @param level 日志级别。
 * @param fmt 文本格式串。
 * @param ... 可变参数列表。
 */
void log_message(log_level_t level, const char* fmt, ...);

#endif

