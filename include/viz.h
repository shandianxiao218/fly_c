/**
 * @file viz.h
 * @brief 可视化数据导出与校验、占位渲染接口。
 */
#ifndef VIZ_H
#define VIZ_H

#include "signal.h"
#include "utils_error.h"

#include <stddef.h>

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief 单条可视化导出记录。
     *        time 字段由调用方提供为 UTF-8 文本（如 ISO8601 或任意标识）。
     */
    typedef struct viz_record_t
    {
        const char* time;          /**< 时间标识（UTF-8） */
        int         sat;           /**< 卫星 PRN */
        int         visible;       /**< 可见性：0/1 */
        double      az_deg;        /**< 方位角（度） */
        double      el_deg;        /**< 仰角（度） */
        double      rx_p_dbm;      /**< 接收功率（dBm） */
        signal_quality_t quality;  /**< 质量等级 */
        double      nav_sp3_err_m; /**< 导航-SP3 差异（米） */
    } viz_record_t;

    /**
     * @brief 导出记录数组为 CSV 文件。
     * @param path 输出文件路径（UTF-8）。
     * @param records 记录数组。
     * @param count 数组元素个数。
     * @return 成功返回 UTILS_ERROR_OK；参数非法/IO 失败返回错误码。
     */
    utils_error_t viz_export_csv(const char* path, const viz_record_t* records, size_t count);

    /**
     * @brief 校验由 viz_export_csv 生成的 CSV 文件格式与字段。
     * @param path 输入 CSV 路径。
     * @return 成功返回 UTILS_ERROR_OK；字段/格式不符返回 UTILS_ERROR_INVALID_ARGUMENT；IO 失败返回 UTILS_ERROR_IO。
     */
    utils_error_t viz_csv_validate_file(const char* path);

    /**
     * @brief 渲染可见性时间线（占位）。
     * @param path 输出文件路径（占位实现不写入实际图像）。
     * @param records 记录数组。
     * @param count 记录数量。
     * @return 参数非法返回 UTILS_ERROR_INVALID_ARGUMENT；占位实现返回 UTILS_ERROR_NOT_IMPLEMENTED。
     */
    utils_error_t viz_render_timelines(const char* path, const viz_record_t* records, size_t count);

    /**
     * @brief 渲染 3D 场景（占位）。
     * @param path 输出文件路径（占位实现不写入实际图像）。
     * @param records 记录数组。
     * @param count 记录数量。
     * @return 参数非法返回 UTILS_ERROR_INVALID_ARGUMENT；占位实现返回 UTILS_ERROR_NOT_IMPLEMENTED。
     */
    utils_error_t viz_render_3d_scene(const char* path, const viz_record_t* records, size_t count);

#ifdef __cplusplus
}
#endif

#endif

