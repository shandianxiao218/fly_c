/**
 * @file track.h
 * @brief 轨迹数据结构与 CSV 加载/采样接口。
 */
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
     * @brief 轨迹点，记录时空姿态与速度信息。
     */
    typedef struct track_point_t
    {
        utils_time_point_t timestamp; /**< 时间戳（UTC） */
        double latitude_deg;          /**< 纬度（度） */
        double longitude_deg;         /**< 经度（度） */
        double height_m;              /**< 高程（米） */
        double pitch_deg;             /**< 俯仰（度） */
        double roll_deg;              /**< 横滚（度） */
        double yaw_deg;               /**< 航向（度） */
        double velocity_north_mps;    /**< 北向速度（m/s） */
        double velocity_east_mps;     /**< 东向速度（m/s） */
        double velocity_up_mps;       /**< 天向速度（m/s） */
    } track_point_t;

    /**
     * @brief 轨迹序列。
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
     * @param capacity 数组容量（元素个数）。
     * @return 成功返回 UTILS_ERROR_OK；参数非法返回 UTILS_ERROR_INVALID_ARGUMENT。
     */
    utils_error_t track_sequence_init(track_sequence_t* sequence, track_point_t* buffer,
                                      size_t capacity);

    /**
     * @brief 重置轨迹序列（清空计数）。
     * @param sequence 轨迹序列指针。
     * @return 成功返回 UTILS_ERROR_OK。
     */
    utils_error_t track_sequence_reset(track_sequence_t* sequence);

    /**
     * @brief 从 CSV 文件加载轨迹数据。
     * @param file_path 轨迹文件路径。
     * @param sequence 轨迹序列指针。
     * @return 成功返回 UTILS_ERROR_OK；文件缺失/格式错误返回相应错误码。
     */
    utils_error_t track_sequence_load_csv(const char* file_path, track_sequence_t* sequence);

    /**
     * @brief 按时间（秒）对轨迹做采样（插值）。
     * @param sequence 轨迹序列指针。
     * @param time_seconds 目标时间（秒）。
     * @param output 输出插值点。
     * @return 成功返回 UTILS_ERROR_OK；越界等返回错误码。
     */
    utils_error_t track_sequence_sample(const track_sequence_t* sequence, double time_seconds,
                                        track_point_t* output);

#ifdef __cplusplus
}
#endif

#endif

