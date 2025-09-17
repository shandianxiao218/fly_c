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
        SIGNAL_QUALITY_POOR = 0,
        SIGNAL_QUALITY_FAIR = 1,
        SIGNAL_QUALITY_GOOD = 2
    } signal_quality_t;

    /**
     * @brief 信号功率估计结果。
     */
    typedef struct signal_power_result_t
    {
        double rx_power_dbm;      /**< 接收功率（dBm）。 */
        signal_quality_t quality; /**< 估计的信号质量等级。 */
    } signal_power_result_t;

    /**
     * @brief 根据信噪比与路径损耗估计接收功率并给出质量等级。
     * @param cn0_db_hz 输入载噪比（dB-Hz）。
     * @param losses_db 路径损耗（dB）。
     * @param output 输出结构体。
     * @return 成功返回 UTILS_ERROR_OK，输入非法返回 UTILS_ERROR_INVALID_ARGUMENT。
     */
    utils_error_t signal_estimate_power(double cn0_db_hz, double losses_db,
                                        signal_power_result_t* output);

    /**
     * @brief 根据信号功率划分质量等级（默认基准 -130 dBm）。
     * @param rx_power_dbm 接收功率（dBm）。
     * @return 信号质量枚举值。
     */
    signal_quality_t signal_classify_quality(double rx_power_dbm);

#ifdef __cplusplus
}
#endif

#endif
