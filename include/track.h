#ifndef TRACK_H
#define TRACK_H

#include "utils_error.h"
#include "utils_time.h"

#include <stddef.h>

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief 轨迹点描述，经纬高和速度分量采用基础单位表示。
     */
    typedef struct track_point_t
    {
        utils_time_point_t timestamp;
        double latitude_deg;
        double longitude_deg;
        double height_m;
        double velocity_north_mps;
        double velocity_east_mps;
        double velocity_up_mps;
    } track_point_t;

    /**
     * @brief 轨迹序列容器。
     */
    typedef struct track_sequence_t
    {
        track_point_t* points;
        size_t capacity;
        size_t count;
    } track_sequence_t;

    /**
     * @brief 初始化轨迹序列容器。
     * @param sequence 序列指针。
     * @param buffer 外部分配的轨迹数组。
     * @param capacity 数组容量。
     * @return UTILS_ERROR_OK 表示成功，输入非法返回 UTILS_ERROR_INVALID_ARGUMENT。
     */
    utils_error_t track_sequence_init(track_sequence_t* sequence, track_point_t* buffer,
                                      size_t capacity);

    /**
     * @brief 复位轨迹序列计数。
     * @param sequence 序列指针。
     * @return UTILS_ERROR_OK 表示成功。
     */
    utils_error_t track_sequence_reset(track_sequence_t* sequence);

    /**
     * @brief 从 CSV 文件加载轨迹。
     * @param file_path 轨迹文件路径。
     * @param sequence 轨迹缓存。
     * @return UTILS_ERROR_OK 表示成功，文件缺失返回 UTILS_ERROR_NOT_FOUND。
     */
    utils_error_t track_sequence_load_csv(const char* file_path, track_sequence_t* sequence);

#ifdef __cplusplus
}
#endif

#endif
