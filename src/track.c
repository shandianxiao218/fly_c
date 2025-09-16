#include "track.h"

#include <string.h>

utils_error_t track_sequence_init(track_sequence_t* sequence, track_point_t* buffer,
                                  size_t capacity)
{
    if (sequence == NULL || buffer == NULL || capacity == 0)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    sequence->points = buffer;
    sequence->capacity = capacity;
    sequence->count = 0U;
    return UTILS_ERROR_OK;
}

utils_error_t track_sequence_reset(track_sequence_t* sequence)
{
    if (sequence == NULL || sequence->points == NULL || sequence->capacity == 0)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    sequence->count = 0U;
    return UTILS_ERROR_OK;
}

utils_error_t track_sequence_load_csv(const char* file_path, track_sequence_t* sequence)
{
    if (file_path == NULL || sequence == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    if (sequence->points == NULL || sequence->capacity == 0)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    if (file_path[0] == '\0')
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    sequence->count = 0U;

    /* 暂未实现读取逻辑，返回文件缺失占位错误。 */
    return UTILS_ERROR_NOT_FOUND;
}
