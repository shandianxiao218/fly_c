#ifndef NAV_H
#define NAV_H

#include "utils_error.h"
#include "utils_time.h"

#include <stddef.h>

#ifdef __cplusplus
extern "C"
{
#endif

    typedef enum nav_system_t
    {
        NAV_SYSTEM_GPS = 0,
        NAV_SYSTEM_BDS = 1
    } nav_system_t;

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

    typedef struct nav_ephemeris_store_t
    {
        nav_ephemeris_t* entries;
        size_t capacity;
        size_t count;
    } nav_ephemeris_store_t;

    typedef struct nav_satellite_state_t
    {
        int prn;
        utils_time_point_t epoch;
        double position_ecef[3];
        double velocity_ecef[3];
    } nav_satellite_state_t;

    /**
     * @brief BDS/GNSS orbit type classification for ephemeris.
     */
    typedef enum nav_orbit_type_t
    {
        NAV_ORBIT_MEO = 0,
        NAV_ORBIT_IGSO = 1,
        NAV_ORBIT_GEO = 2
    } nav_orbit_type_t;

    utils_error_t nav_ephemeris_store_init(nav_ephemeris_store_t* store, nav_ephemeris_t* buffer,
                                           size_t capacity);

    utils_error_t nav_ephemeris_store_reset(nav_ephemeris_store_t* store);

    utils_error_t nav_load_broadcast_ephemeris(const char* file_path, nav_ephemeris_store_t* store);

    utils_error_t nav_propagate_satellite(const nav_ephemeris_store_t* store, int prn,
                                          const utils_time_point_t* target_time,
                                          nav_satellite_state_t* state);

    /**
     * @brief Propagate a satellite state for a specific navigation system.
     * @param store Ephemeris store.
     * @param system Navigation system (GPS/BDS).
     * @param prn Satellite PRN within the system namespace.
     * @param target_time Target time in UTC.
     * @param state Output state (ECEF position/velocity at target_time).
     * @return UTILS_ERROR_OK on success; error code otherwise.
     */
    utils_error_t nav_propagate_satellite2(const nav_ephemeris_store_t* store, nav_system_t system,
                                           int prn, const utils_time_point_t* target_time,
                                           nav_satellite_state_t* state);

    /**
     * @brief 使用广播星历求得卫星位置，并与 SP3 位置求欧氏距离。
     * @param store 星历存储区。
     * @param prn 卫星 PRN。
     * @param target_time 目标时刻（UTC）。
     * @param sp3_file_path SP3 数据路径。
     * @param distance_m 输出广播与 SP3 位置差的模长（米）。
     * @return 执行状态码。
     */
    utils_error_t nav_compare_with_sp3(const nav_ephemeris_store_t* store, int prn,
                                       const utils_time_point_t* target_time,
                                       const char* sp3_file_path, double* distance_m);

    /**
     * @brief Classify orbit type (MEO/IGSO/GEO) from broadcast ephemeris.
     *        For non-BDS systems, returns NAV_ORBIT_MEO.
     * @param eph Pointer to ephemeris entry.
     * @return Orbit type classification.
     */
    nav_orbit_type_t nav_detect_orbit_type(const nav_ephemeris_t* eph);

#ifdef __cplusplus
}
#endif

#endif
