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
     *        time 字段由调用方直接提供为 UTF-8 文本（例如 ISO8601 或任意标识）。
     */
    typedef struct viz_record_t
    {
        const char* time;         /**< 时间标识（UTF-8），不做解析，直接写入 */
        int sat;                  /**< 卫星 PRN */
        int visible;              /**< 可见性：0/1 */
        double az_deg;            /**< 方位角（度） */
        double el_deg;            /**< 仰角（度） */
        double rx_p_dbm;          /**< 接收功率（dBm） */
        signal_quality_t quality; /**< 质量等级（POOR/FAIR/GOOD） */
        double nav_sp3_err_m;     /**< 导航-SP3 差异（米） */
    } viz_record_t;

    /**
     * @brief Export visualization records to CSV file.
     * @param path Output file path (UTF-8).
     * @param records Array of records to export.
     * @param count Number of elements in records.
     * @return UTILS_ERROR_OK on success; UTILS_ERROR_INVALID_ARGUMENT for bad inputs;
     * UTILS_ERROR_IO for I/O failures.
     */
    utils_error_t viz_export_csv(const char* path, const viz_record_t* records, size_t count);

    /**
     * @brief Validate CSV file produced by viz_export_csv.
     * @param path 输入 CSV 路径。
     * @return UTILS_ERROR_OK 表示校验通过；
     *         UTILS_ERROR_INVALID_ARGUMENT 表示字段/格式不符合；
     *         UTILS_ERROR_IO 表示无法读取文件。
     */
    utils_error_t viz_csv_validate_file(const char* path);

    /**
     * @brief Render visibility timelines placeholder.
     * @param path 输出文件路径（UTF-8），占位实现不写入实际图像。
     * @param records 记录数组。
     * @param count 记录数量。
     * @return 参数非法返回 UTILS_ERROR_INVALID_ARGUMENT；占位实现返回 UTILS_ERROR_NOT_IMPLEMENTED。
     */
    utils_error_t viz_render_timelines(const char* path, const viz_record_t* records, size_t count);

    /**
     * @brief Render 3D scene placeholder.
     * @param path 输出文件路径（UTF-8），占位实现不写入实际图像。
     * @param records 记录数组。
     * @param count 记录数量。
     * @return 参数非法返回 UTILS_ERROR_INVALID_ARGUMENT；占位实现返回 UTILS_ERROR_NOT_IMPLEMENTED。
     */
    utils_error_t viz_render_3d_scene(const char* path, const viz_record_t* records, size_t count);

#ifdef __cplusplus
}
#endif

#endif
