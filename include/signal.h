/**
 * @file signal.h
 * @brief 信号功率估计与质量评定接口。
 */
#ifndef SIGNAL_H
#define SIGNAL_H

#include "utils_error.h"

#include <stddef.h>

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief 信号质量等级。
     */
    typedef enum signal_quality_t
    {
        SIGNAL_QUALITY_POOR = 0, /**< 较差 */
        SIGNAL_QUALITY_FAIR = 1, /**< 一般 */
        SIGNAL_QUALITY_GOOD = 2  /**< 良好 */
    } signal_quality_t;

    /**
     * @brief 信号功率估计结果。
     */
    typedef struct signal_power_result_t
    {
        double rx_power_dbm;      /**< 接收功率（dBm） */
        signal_quality_t quality; /**< 质量等级 */
    } signal_power_result_t;

    /**
     * @brief 根据 C/N0 与路径损耗估计接收功率，并给出质量等级。
     * @param cn0_db_hz 载噪比（dB-Hz）。
     * @param losses_db 路径损耗（dB）。
     * @param output 结果结构体指针。
     * @return 成功返回 UTILS_ERROR_OK；参数非法返回 UTILS_ERROR_INVALID_ARGUMENT。
     */
    utils_error_t signal_estimate_power(double cn0_db_hz, double losses_db,
                                        signal_power_result_t* output);

    /**
     * @brief 按接收功率阈值划分质量等级（默认阈值 -130 dBm）。
     * @param rx_power_dbm 接收功率（dBm）。
     * @return 质量等级枚举。
     */
    signal_quality_t signal_classify_quality(double rx_power_dbm);

#ifdef __cplusplus
}
#endif

#endif

