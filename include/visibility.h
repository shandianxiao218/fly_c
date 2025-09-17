#ifndef VISIBILITY_H
#define VISIBILITY_H

#include "nav.h"
#include "track.h"
#include "utils_error.h"
#include "utils_math.h"

#include <stddef.h>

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
     * @brief 可见性占位接口，尚未实现具体算法。
     * @param input 输入轨迹与卫星状态。
     * @param output 输出容器。
     * @return 参数无效或容量不足时返回对应错误码，目前主体返回 UTILS_ERROR_NOT_IMPLEMENTED。
     */
    utils_error_t visibility_eval(const visibility_input_t* input, visibility_output_t* output);

#ifdef __cplusplus
}
#endif

#endif
