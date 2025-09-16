#include "nav.h"

#include <string.h>

utils_error_t nav_ephemeris_store_init(nav_ephemeris_store_t* store, nav_ephemeris_t* buffer,
                                       size_t capacity)
{
    if (store == NULL || buffer == NULL || capacity == 0)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    store->entries = buffer;
    store->capacity = capacity;
    store->count = 0U;
    return UTILS_ERROR_OK;
}

utils_error_t nav_ephemeris_store_reset(nav_ephemeris_store_t* store)
{
    if (store == NULL || store->entries == NULL || store->capacity == 0)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    store->count = 0U;
    return UTILS_ERROR_OK;
}

utils_error_t nav_load_broadcast_ephemeris(const char* file_path, nav_ephemeris_store_t* store)
{
    if (file_path == NULL || store == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    if (store->entries == NULL || store->capacity == 0)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    if (file_path[0] == '\0')
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    store->count = 0U;

    /* 暂未实现具体解析逻辑，返回文件缺失占位错误。 */
    return UTILS_ERROR_NOT_FOUND;
}
