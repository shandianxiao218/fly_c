/**
 * @file nav.h
 * @brief 广播星历加载与传播、SP3 对比、轨道类型判定接口。
 */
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
     * @brief 导航系统标识。
     */
    typedef enum nav_system_t
    {
        NAV_SYSTEM_GPS = 0,
        NAV_SYSTEM_BDS = 1
    } nav_system_t;

    /**
     * @brief 广播星历条目（按 RINEX 字段存储）。
     */
    typedef struct nav_ephemeris_t
    {
        int prn;
        nav_system_t system;
        utils_time_point_t epoch;
        double af0;
        double af1;
        double af2;
        double iode;
        double crs;
        double delta_n;
        double mean_anomaly;
        double cuc;
        double eccentricity;
        double cus;
        double sqrt_a;
        double toe_seconds;
        double cic;
        double omega_zero;
        double cis;
        double inclination;
        double crc;
        double argument_of_perigee;
        double omega_dot;
        double idot;
        int week;
        double tgd1;
        double tgd2;
    } nav_ephemeris_t;

    /**
     * @brief 星历存储容器。
     */
    typedef struct nav_ephemeris_store_t
    {
        nav_ephemeris_t* entries;
        size_t capacity;
        size_t count;
    } nav_ephemeris_store_t;

    /**
     * @brief 卫星状态（ECEF 位置/速度，UTC 时标）。
     */
    typedef struct nav_satellite_state_t
    {
        int prn;
        utils_time_point_t epoch;
        double position_ecef[3];
        double velocity_ecef[3];
    } nav_satellite_state_t;

    /**
     * @brief BDS/GNSS 轨道类型。
     */
    typedef enum nav_orbit_type_t
    {
        NAV_ORBIT_MEO = 0,
        NAV_ORBIT_IGSO = 1,
        NAV_ORBIT_GEO = 2
    } nav_orbit_type_t;

    /**
     * @brief 初始化星历存储区。
     * @param store 存储结构指针。
     * @param buffer 外部分配的星历数组。
     * @param capacity 数组容量（元素个数）。
     * @return UTILS_ERROR_OK 表示成功；参数非法返回 UTILS_ERROR_INVALID_ARGUMENT。
     */
    utils_error_t nav_ephemeris_store_init(nav_ephemeris_store_t* store, nav_ephemeris_t* buffer,
                                           size_t capacity);

    /**
     * @brief 清空存储中的星历条目。
     * @param store 存储结构指针。
     * @return UTILS_ERROR_OK 表示成功；参数非法返回 UTILS_ERROR_INVALID_ARGUMENT。
     */
    utils_error_t nav_ephemeris_store_reset(nav_ephemeris_store_t* store);

    /**
     * @brief 从 RINEX 导航文件加载广播星历。
     * @param file_path RINEX 导航文件路径（UTF-8）。
     * @param store 目标存储。
     * @return UTILS_ERROR_OK 表示成功；
     *         UTILS_ERROR_NOT_FOUND 文件缺失；
     *         UTILS_ERROR_INVALID_ARGUMENT 格式错误或参数非法；
     *         UTILS_ERROR_OUT_OF_RANGE 容量不足。
     */
    utils_error_t nav_load_broadcast_ephemeris(const char* file_path, nav_ephemeris_store_t* store);

    /**
     * @brief 传播指定 PRN 的卫星至目标 UTC 时刻，输出 ECEF 位置/速度。
     * @param store 星历存储。
     * @param prn 卫星 PRN（在各自系统命名空间内）。
     * @param target_time 目标时刻（UTC）。
     * @param state 输出状态（位置/速度）。
     * @return UTILS_ERROR_OK 表示成功；未找到返回 UTILS_ERROR_NOT_FOUND；参数非法返回错误码。
     */
    utils_error_t nav_propagate_satellite(const nav_ephemeris_store_t* store, nav_system_t system,
                                          int prn, const utils_time_point_t* target_time,
                                          nav_satellite_state_t* state);

    /* 说明：已合并原 nav_propagate_satellite2 功能到 nav_propagate_satellite。
     * 约定：传入负 PRN 表示强制使用 BDS，PRN 取绝对值。*/

    /**
     * @brief 使用广播星历传播位置，并与 SP3 位置做欧氏距离对比。
     * @param store 星历存储。
     * @param prn 卫星 PRN。
     * @param target_time 目标时刻（UTC）。
     * @param sp3_file_path SP3 文件路径。
     * @param distance_m 输出传播与 SP3 的位置差（米）。
     * @return 执行状态码。
     */
    utils_error_t nav_compare_with_sp3(const nav_ephemeris_store_t* store, nav_system_t system,
                                       int prn, const utils_time_point_t* target_time,
                                       const char* sp3_file_path, double* distance_m);

    /**
     * @brief 从广播星历判定轨道类型（MEO/IGSO/GEO），非 BDS 系统一律返回 MEO。
     * @param eph 星历条目。
     * @return 轨道类型枚举。
     */
    nav_orbit_type_t nav_detect_orbit_type(const nav_ephemeris_t* eph);

#ifdef __cplusplus
}
#endif

#endif
