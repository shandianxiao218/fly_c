#ifndef NAV_H
#define NAV_H

#include "utils_error.h"
#include "utils_time.h"

#include <stddef.h>

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief 广播星历关键参数，暂不包含完整ICD字段。
     */
    typedef struct nav_ephemeris_t
    {
        int prn;
        double toe_seconds;
        double sqrt_a;
        double eccentricity;
        double inclination;
    } nav_ephemeris_t;

    /**
     * @brief 星历存储结构，用于缓存加载后的导航数据。
     */
    typedef struct nav_ephemeris_store_t
    {
        nav_ephemeris_t* entries;
        size_t capacity;
        size_t count;
    } nav_ephemeris_store_t;

    /**
     * @brief 卫星传播结果，提供 ECEF 位置与速度。
     */
    typedef struct nav_satellite_state_t
    {
        int prn;
        utils_time_point_t epoch;
        double position_ecef[3];
        double velocity_ecef[3];
    } nav_satellite_state_t;

    /**
     * @brief 初始化星历存储结构。
     * @param store 星历存储指针。
     * @param buffer 外部分配的星历数组。
     * @param capacity 数组容量。
     * @return UTILS_ERROR_OK 表示成功，其余值说明参数非法。
     */
    utils_error_t nav_ephemeris_store_init(nav_ephemeris_store_t* store, nav_ephemeris_t* buffer,
                                           size_t capacity);

    /**
     * @brief 将星历存储计数复位为零。
     * @param store 星历存储指针。
     * @return UTILS_ERROR_OK 表示成功。
     */
    utils_error_t nav_ephemeris_store_reset(nav_ephemeris_store_t* store);

    /**
     * @brief 从广播星历文件加载导航数据。
     * @param file_path RINEX 星历文件路径。
     * @param store 星历存储目标。
     * @return UTILS_ERROR_OK 表示成功，若文件不存在返回 UTILS_ERROR_NOT_FOUND。
     */
    utils_error_t nav_load_broadcast_ephemeris(const char* file_path, nav_ephemeris_store_t* store);

    /**
     * @brief 传播指定 PRN 卫星至目标时刻，占位接口。
     * @param store 星历存储，需包含目标卫星记录。
     * @param prn 卫星 PRN。
     * @param target_time 目标时间。
     * @param state 输出卫星状态。
     * @return 目前返回 UTILS_ERROR_NOT_IMPLEMENTED，占位用途；参数非法或星历缺失时返回对应错误码。
     */
    utils_error_t nav_propagate_satellite(const nav_ephemeris_store_t* store, int prn,
                                          const utils_time_point_t* target_time,
                                          nav_satellite_state_t* state);

#ifdef __cplusplus
}
#endif

#endif
