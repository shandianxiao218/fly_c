/**
 * @file utils_config.h
 * @brief 简单键值配置加载与默认值初始化。
 */
#ifndef UTILS_CONFIG_H
#define UTILS_CONFIG_H

#include "log.h"

#define UTILS_CONFIG_PATH_MAX 260

/**
 * @brief 应用配置项。
 */
typedef struct utils_config_t
{
    char storage_root[UTILS_CONFIG_PATH_MAX]; /**< 数据根目录 */
    log_level_t log_level;                    /**< 日志级别 */
    int gpst_utc_leap_override;               /**< GPST-UTC 闰秒覆盖（<0 表示按表推断） */
    int gpst_minus_bdt;                       /**< GPST-BDT 差值（秒），<=0 表示默认 14 */
} utils_config_t;

/**
 * @brief 用默认值初始化配置。
 * @param config 配置结构体指针。
 */
void utils_config_init_defaults(utils_config_t* config);

/**
 * @brief 从文件加载配置键值（不会清空未涉及字段）。
 * @param path 配置文件路径。
 * @param config 目标配置结构体（建议先初始化默认值）。
 * @return 0 表示成功，非 0 表示读取失败。
 */
int utils_config_load(const char* path, utils_config_t* config);

#endif

