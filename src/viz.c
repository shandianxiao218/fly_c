#include "viz.h"

#include <errno.h>
#include <stdio.h>

/*
 * 内部：质量枚举转文本。
 */
static const char* viz_quality_to_text(signal_quality_t q)
{
    switch (q)
    {
    case SIGNAL_QUALITY_POOR:
        return "POOR";
    case SIGNAL_QUALITY_FAIR:
        return "FAIR";
    case SIGNAL_QUALITY_GOOD:
        return "GOOD";
    default:
        return "POOR";
    }
}

/**
 * @brief Export visualization records to CSV file.
 */
utils_error_t viz_export_csv(const char* path, const viz_record_t* records, size_t count)
{
    if (path == NULL || records == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    FILE* fp = fopen(path, "wb");
    if (fp == NULL)
    {
        return UTILS_ERROR_IO;
    }

    /* 写表头 */
    if (fprintf(fp, "time,sat,visible,az_deg,el_deg,rx_p_dbm,quality,nav_sp3_err_m\n") < 0)
    {
        fclose(fp);
        return UTILS_ERROR_IO;
    }

    for (size_t i = 0; i < count; ++i)
    {
        const viz_record_t* r = &records[i];
        if (r->time == NULL)
        {
            fclose(fp);
            return UTILS_ERROR_INVALID_ARGUMENT;
        }

        /*
         * 数值采用固定小数位，便于测试稳定比较：
         * - az/el/nav_sp3_err_m：3 位小数
         * - rx_p_dbm：1 位小数
         */
        int n =
            fprintf(fp, "%s,%d,%d,%.3f,%.3f,%.1f,%s,%.3f\n", r->time, r->sat, r->visible, r->az_deg,
                    r->el_deg, r->rx_p_dbm, viz_quality_to_text(r->quality), r->nav_sp3_err_m);
        if (n < 0)
        {
            fclose(fp);
            return UTILS_ERROR_IO;
        }
    }

    if (fclose(fp) != 0)
    {
        return UTILS_ERROR_IO;
    }

    return UTILS_ERROR_OK;
}

/**
 * @brief 占位：渲染可见性时间线。
 */
utils_error_t viz_render_timelines(const char* path, const viz_record_t* records, size_t count)
{
    if (path == NULL || records == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    (void)count;
    return UTILS_ERROR_NOT_IMPLEMENTED;
}

/**
 * @brief 占位：渲染3D场景。
 */
utils_error_t viz_render_3d_scene(const char* path, const viz_record_t* records, size_t count)
{
    if (path == NULL || records == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    (void)count;
    return UTILS_ERROR_NOT_IMPLEMENTED;
}
