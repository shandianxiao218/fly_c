/**
 * @file utils_time.h
 * @brief 时间系统（UTC/GPST/BDT）转换与闰秒处理。
 */
#ifndef UTILS_TIME_H
#define UTILS_TIME_H

#include "utils_error.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief 支持的时间系统标识。
     */
    typedef enum utils_time_system_t
    {
        UTILS_TIME_SYSTEM_UTC = 0,  /**< 协调世界时 */
        UTILS_TIME_SYSTEM_GPST = 1, /**< GPS 时间 */
        UTILS_TIME_SYSTEM_BDT = 2   /**< 北斗时间 */
    } utils_time_system_t;

    /**
     * @brief 日历时间戳（支持小数秒）。
     */
    typedef struct utils_time_point_t
    {
        int year;
        int month;
        int day;
        int hour;
        int minute;
        double second;
    } utils_time_point_t;

    /**
     * @brief 时间转换上下文配置。
     */
    typedef struct utils_time_context_t
    {
        int override_leap_seconds; /**< 覆盖 GPST-UTC 闰秒（<0 表示自动查表） */
        int gpst_minus_bdt;        /**< GPST-BDT 差值（秒），<=0 表示默认 14 */
    } utils_time_context_t;

    /**
     * @brief 初始化时间转换上下文为默认参数。
     * @param ctx 上下文指针。
     */
    void utils_time_context_init(utils_time_context_t* ctx);

    /**
     * @brief 获取指定 UTC 时刻的 GPST-UTC 闰秒数。
     * @param utc_time UTC 时间。
     * @param ctx 可选上下文（NULL 表示默认）。
     * @param leap_seconds 输出闰秒。
     * @return UTILS_ERROR_OK 或错误码。
     */
    utils_error_t utils_time_get_leap_seconds(const utils_time_point_t* utc_time,
                                              const utils_time_context_t* ctx, int* leap_seconds);

    /**
     * @brief 在不同时间系统之间转换。
     * @param src 源时间值。
     * @param src_system 源时间系统。
     * @param dst_system 目标时间系统。
     * @param ctx 可选上下文（NULL 表示默认）。
     * @param dst 输出目标时间。
     * @return UTILS_ERROR_OK 或错误码。
     */
    utils_error_t utils_time_convert(const utils_time_point_t* src, utils_time_system_t src_system,
                                     utils_time_system_t dst_system,
                                     const utils_time_context_t* ctx, utils_time_point_t* dst);

#ifdef __cplusplus
}
#endif

#endif

