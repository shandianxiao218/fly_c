#ifndef UTILS_TIME_H
#define UTILS_TIME_H

#include "utils_error.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief Time system identifiers supported by conversion utilities.
     */
    typedef enum utils_time_system_t
    {
        UTILS_TIME_SYSTEM_UTC = 0,
        UTILS_TIME_SYSTEM_GPST = 1,
        UTILS_TIME_SYSTEM_BDT = 2
    } utils_time_system_t;

    /**
     * @brief Calendar based timestamp with fractional seconds resolution.
     */
    typedef struct utils_time_point_t
    {
        int year;
        int month;
        int day;
        int hour;
        int minute;
        double second;
    } utils_time_point_t;

    /**
     * @brief Configuration options for time conversion behaviour.
     */
    typedef struct utils_time_context_t
    {
        int override_leap_seconds;
        int gpst_minus_bdt;
    } utils_time_context_t;

    /**
     * @brief Initialize a time conversion context with default parameters.
     * @param ctx Pointer to the context structure to initialize.
     */
    void utils_time_context_init(utils_time_context_t* ctx);

    /**
     * @brief Obtain leap seconds for a UTC instant.
     * @param utc_time Input UTC time.
     * @param ctx Optional context, NULL uses defaults.
     * @param leap_seconds Output leap seconds between GPST and UTC.
     * @return UTILS_ERROR_OK 表示成功，其余见 utils_error_t。
     */
    utils_error_t utils_time_get_leap_seconds(const utils_time_point_t* utc_time,
                                              const utils_time_context_t* ctx, int* leap_seconds);

    /**
     * @brief Convert a time point between supported time systems.
     * @param src Source time value.
     * @param src_system Time system of the source value.
     * @param dst_system Desired time system for the result.
     * @param ctx Optional conversion context, NULL uses defaults.
     * @param dst Output container for the converted time.
     * @return UTILS_ERROR_OK 表示成功，其余见 utils_error_t。
     */
    utils_error_t utils_time_convert(const utils_time_point_t* src, utils_time_system_t src_system,
                                     utils_time_system_t dst_system,
                                     const utils_time_context_t* ctx, utils_time_point_t* dst);

#ifdef __cplusplus
}
#endif

#endif
