#ifndef UTILS_CONFIG_H
#define UTILS_CONFIG_H

#include "log.h"

#define UTILS_CONFIG_PATH_MAX 260

/**
 * @brief Application configuration loaded from simple key-value files.
 */
typedef struct utils_config_t
{
    char storage_root[UTILS_CONFIG_PATH_MAX];
    log_level_t log_level;
    int gpst_utc_leap_override;
    int gpst_minus_bdt;
} utils_config_t;

/**
 * @brief Initialize configuration with default values.
 * @param config Configuration structure to populate.
 */
void utils_config_init_defaults(utils_config_t* config);

/**
 * @brief Load configuration entries from a file.
 * @param path Path to the configuration file.
 * @param config Configuration structure to update (should be default-initialized first).
 * @return 0 on success, non-zero if the file cannot be read.
 */
int utils_config_load(const char* path, utils_config_t* config);

#endif
