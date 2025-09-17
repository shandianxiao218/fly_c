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
     * @brief 可见性评估输入集合，包含轨迹点与卫星状态数组。
     */
    typedef struct visibility_input_t
    {
        const track_point_t* track;
        size_t track_count;
        const nav_satellite_state_t* satellites;
        size_t satellite_count;
        utils_math_lla_t reference_lla;
        double elevation_threshold_deg; /**< 可见性判定仿角阈值(度)。为 0 时使用
                                           VISIBILITY_DEFAULT_ELEVATION_THRESHOLD_DEG。*/
    } visibility_input_t;

    /**
     * @brief 单颗卫星可见性结果。
     */
    typedef struct visibility_result_t
    {
        int prn;
        int is_visible;
    } visibility_result_t;

    /**
     * @brief 可见性评估输出集合。
     */
    typedef struct visibility_output_t
    {
        visibility_result_t* results;
        size_t capacity;
        size_t count;
    } visibility_output_t;

    /**
     * @brief 执行位置可见性评估。
     * @param input 输入轨迹点、卫星状态及阈值配置。
     * @param output 输出可见性结果容器。
     * @return 成功时返回 UTILS_ERROR_OK，参数错误或资源不足返回对应错误码。
     * @note input->elevation_threshold_deg 为 0 时，将使用
     * VISIBILITY_DEFAULT_ELEVATION_THRESHOLD_DEG。
     */
    utils_error_t visibility_eval(const visibility_input_t* input, visibility_output_t* output);

#ifdef __cplusplus
}
#endif

#endif
