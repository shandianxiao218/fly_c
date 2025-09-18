/**
 * @file visibility.h
 * @brief 卫星可见性评估接口。
 */
#ifndef VISIBILITY_H
#define VISIBILITY_H

#include "nav.h"
#include "track.h"
#include "utils_error.h"
#include "utils_math.h"

#include <stddef.h>

#define VISIBILITY_DEFAULT_ELEVATION_THRESHOLD_DEG 5.0

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief 可见性评估输入（轨迹点集合 + 卫星状态集合）。
     */
    typedef struct visibility_input_t
    {
        const track_point_t* track;
        size_t track_count;
        const nav_satellite_state_t* satellites;
        size_t satellite_count;
        utils_math_lla_t reference_lla;
        double elevation_threshold_deg; /**< 仰角阈值（度）；为 0 则使用默认阈值 */
    } visibility_input_t;

    /**
     * @brief 单个卫星在某时刻的可见性结果。
     */
    typedef struct visibility_result_t
    {
        int prn;       /**< 卫星 PRN */
        int is_visible;/**< 0/1 是否可见 */
    } visibility_result_t;

    /**
     * @brief 可见性评估输出容器。
     */
    typedef struct visibility_output_t
    {
        visibility_result_t* results;
        size_t capacity;
        size_t count;
    } visibility_output_t;

    /**
     * @brief 执行可见性评估。
     * @param input 轨迹/卫星状态/参考点与阈值。
     * @param output 评估结果数组。
     * @return 成功返回 UTILS_ERROR_OK；参数非法或容量不足返回错误码。
     */
    utils_error_t visibility_eval(const visibility_input_t* input, visibility_output_t* output);

#ifdef __cplusplus
}
#endif

#endif

