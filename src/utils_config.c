#include "utils_config.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define UTILS_CONFIG_DEFAULT_STORAGE "./storage"
#define UTILS_CONFIG_DEFAULT_LOG_LEVEL LOG_LEVEL_INFO
#define UTILS_CONFIG_DEFAULT_LEAP_OVERRIDE -1
#define UTILS_CONFIG_DEFAULT_GPS_MINUS_BDT 14

static void utils_config_trim(char* text)
{
    if (text == NULL)
    {
        return;
    }

    char* start = text;
    while (*start != '\0' && isspace((unsigned char)(*start)))
    {
        ++start;
    }

    char* end = start + strlen(start);
    while (end > start && isspace((unsigned char)(*(end - 1))))
    {
        --end;
    }

    size_t length = (size_t)(end - start);
    if (text != start && length > 0)
    {
        memmove(text, start, length);
    }
    text[length] = '\0';
}

static void utils_config_to_lower(char* text)
{
    if (text == NULL)
    {
        return;
    }

    for (; *text != '\0'; ++text)
    {
        *text = (char)tolower((unsigned char)(*text));
    }
}

static int utils_config_parse_log_level(const char* value, log_level_t* out_level)
{
    if (value == NULL || out_level == NULL)
    {
        return -1;
    }

    char buffer[16];
    size_t length = strlen(value);
    if (length >= sizeof(buffer))
    {
        return -1;
    }

    for (size_t i = 0; i < length; ++i)
    {
        buffer[i] = (char)tolower((unsigned char)value[i]);
    }
    buffer[length] = '\0';

    if (strcmp(buffer, "debug") == 0)
    {
        *out_level = LOG_LEVEL_DEBUG;
        return 0;
    }
    if (strcmp(buffer, "info") == 0)
    {
        *out_level = LOG_LEVEL_INFO;
        return 0;
    }
    if (strcmp(buffer, "warn") == 0 || strcmp(buffer, "warning") == 0)
    {
        *out_level = LOG_LEVEL_WARN;
        return 0;
    }
    if (strcmp(buffer, "error") == 0)
    {
        *out_level = LOG_LEVEL_ERROR;
        return 0;
    }

    return -1;
}

void utils_config_init_defaults(utils_config_t* config)
{
    if (config == NULL)
    {
        return;
    }

    memset(config->storage_root, 0, sizeof(config->storage_root));
    strncpy(config->storage_root, UTILS_CONFIG_DEFAULT_STORAGE, sizeof(config->storage_root) - 1);
    config->log_level = UTILS_CONFIG_DEFAULT_LOG_LEVEL;
    config->gpst_utc_leap_override = UTILS_CONFIG_DEFAULT_LEAP_OVERRIDE;
    config->gpst_minus_bdt = UTILS_CONFIG_DEFAULT_GPS_MINUS_BDT;
}

static void utils_config_apply_key(utils_config_t* config, const char* key, const char* value)
{
    if (config == NULL || key == NULL || value == NULL)
    {
        return;
    }

    char key_buffer[64];
    size_t key_length = strlen(key);
    if (key_length >= sizeof(key_buffer))
    {
        return;
    }

    memcpy(key_buffer, key, key_length + 1);
    utils_config_to_lower(key_buffer);

    if (strcmp(key_buffer, "storage_root") == 0)
    {
        strncpy(config->storage_root, value, sizeof(config->storage_root) - 1);
        config->storage_root[sizeof(config->storage_root) - 1] = '\0';
    }
    else if (strcmp(key_buffer, "log_level") == 0)
    {
        log_level_t parsed_level = LOG_LEVEL_INFO;
        if (utils_config_parse_log_level(value, &parsed_level) == 0)
        {
            config->log_level = parsed_level;
        }
    }
    else if (strcmp(key_buffer, "leap_seconds") == 0)
    {
        char* end_ptr = NULL;
        long parsed = strtol(value, &end_ptr, 10);
        if (end_ptr != value)
        {
            config->gpst_utc_leap_override = (int)parsed;
        }
    }
    else if (strcmp(key_buffer, "gpst_minus_bdt") == 0)
    {
        char* end_ptr = NULL;
        long parsed = strtol(value, &end_ptr, 10);
        if (end_ptr != value)
        {
            config->gpst_minus_bdt = (int)parsed;
        }
    }
}

int utils_config_load(const char* path, utils_config_t* config)
{
    if (path == NULL || config == NULL)
    {
        return -1;
    }

    FILE* file = fopen(path, "r");
    if (file == NULL)
    {
        return -1;
    }

    char line[512];
    while (fgets(line, sizeof(line), file) != NULL)
    {
        char* comment = strchr(line, '#');
        if (comment != NULL)
        {
            *comment = '\0';
        }
        comment = strchr(line, ';');
        if (comment != NULL)
        {
            *comment = '\0';
        }

        utils_config_trim(line);
        if (line[0] == '\0')
        {
            continue;
        }

        char* equal = strchr(line, '=');
        if (equal == NULL)
        {
            continue;
        }

        *equal = '\0';
        char* key = line;
        char* value = equal + 1;
        utils_config_trim(key);
        utils_config_trim(value);

        if (key[0] == '\0')
        {
            continue;
        }

        utils_config_apply_key(config, key, value);
    }

    fclose(file);
    return 0;
}
