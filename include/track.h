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
     * @brief 轨迹点数据结构，记录经纬高、姿态与速度信息。
     */
    typedef struct track_point_t
    {
        utils_time_point_t timestamp;
        double latitude_deg;
        double longitude_deg;
        double height_m;
        double pitch_deg;
        double roll_deg;
        double yaw_deg;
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
     * @brief 初始化轨迹序列。
     * @param sequence 轨迹序列指针。
     * @param buffer 外部分配的轨迹数组。
     * @param capacity 数组容量。
     * @return 成功返回 UTILS_ERROR_OK，参数非法返回 UTILS_ERROR_INVALID_ARGUMENT。
     */
    utils_error_t track_sequence_init(track_sequence_t* sequence, track_point_t* buffer,
                                      size_t capacity);

    /**
     * @brief 清空轨迹序列。
     * @param sequence 轨迹序列指针。
     * @return 成功返回 UTILS_ERROR_OK。
     */
    utils_error_t track_sequence_reset(track_sequence_t* sequence);

    /**
     * @brief 从 CSV 文件加载轨迹数据。
     * @param file_path 轨迹文件路径。
     * @param sequence 轨迹序列指针。
     * @return 成功返回 UTILS_ERROR_OK，文件缺失或格式错误返回相应错误码。
     */
    utils_error_t track_sequence_load_csv(const char* file_path, track_sequence_t* sequence);

    /**
     * @brief 按时间线性插值轨迹点。
     * @param sequence 轨迹序列指针。
     * @param time_seconds 目标时间（秒）。
     * @param output 输出插值结果。
     * @return 成功返回 UTILS_ERROR_OK，序列非法或无数据时返回错误码。
     */
    utils_error_t track_sequence_sample(const track_sequence_t* sequence, double time_seconds,
                                        track_point_t* output);

#ifdef __cplusplus
}
#endif

#endif
