#include "viz.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

/* 内部：去除行尾换行 */
static void viz_chomp(char* s)
{
    if (!s)
        return;
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r'))
    {
        s[n - 1] = '\0';
        --n;
    }
}

/* 内部：严格解析整数 */
static int viz_parse_int(const char* t, int* out)
{
    if (!t || !out)
        return 0;
    char* end = NULL;
    errno = 0;
    long v = strtol(t, &end, 10);
    if (t == end || *end != '\0')
        return 0;
    if (errno == ERANGE)
        return 0;
    int vi = (int)v;
    if ((long)vi != v)
        return 0;
    *out = vi;
    return 1;
}

/* 内部：严格解析浮点 */
static int viz_parse_double(const char* t, double* out)
{
    if (!t || !out)
        return 0;
    char* end = NULL;
    double v = strtod(t, &end);
    if (t == end || *end != '\0')
        return 0;
    *out = v;
    return 1;
}

/**
 * @brief 校验 CSV 内容。
 */
utils_error_t viz_csv_validate_file(const char* path)
{
    if (path == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    FILE* fp = fopen(path, "rb");
    if (fp == NULL)
    {
        return UTILS_ERROR_IO;
    }

    char line[512];
    if (fgets(line, sizeof(line), fp) == NULL)
    {
        fclose(fp);
        return UTILS_ERROR_IO;
    }
    viz_chomp(line);
    if (strcmp(line, "time,sat,visible,az_deg,el_deg,rx_p_dbm,quality,nav_sp3_err_m") != 0)
    {
        fclose(fp);
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        viz_chomp(line);
        if (line[0] == '\0')
        {
            continue;
        }

        /* 拆分字段 */
        char* fields[8] = {0};
        size_t idx = 0;
        char* p = line;
        while (idx < 8)
        {
            fields[idx++] = p;
            char* comma = strchr(p, ',');
            if (!comma)
            {
                break;
            }
            *comma = '\0';
            p = comma + 1;
        }
        if (idx != 8)
        {
            fclose(fp);
            return UTILS_ERROR_INVALID_ARGUMENT;
        }

        /* 字段校验 */
        if (fields[0] == NULL || fields[0][0] == '\0')
        {
            fclose(fp);
            return UTILS_ERROR_INVALID_ARGUMENT;
        }

        int sat = 0, vis = 0;
        if (!viz_parse_int(fields[1], &sat) || sat < 0)
        {
            fclose(fp);
            return UTILS_ERROR_INVALID_ARGUMENT;
        }
        if (!viz_parse_int(fields[2], &vis) || (vis != 0 && vis != 1))
        {
            fclose(fp);
            return UTILS_ERROR_INVALID_ARGUMENT;
        }

        double az = 0.0, el = 0.0, rx = 0.0, errm = 0.0;
        if (!viz_parse_double(fields[3], &az) || az < -360.0 || az > 360.0)
        {
            fclose(fp);
            return UTILS_ERROR_INVALID_ARGUMENT;
        }
        if (!viz_parse_double(fields[4], &el) || el < -90.0 || el > 90.0)
        {
            fclose(fp);
            return UTILS_ERROR_INVALID_ARGUMENT;
        }
        if (!viz_parse_double(fields[5], &rx))
        {
            fclose(fp);
            return UTILS_ERROR_INVALID_ARGUMENT;
        }
        if (strcmp(fields[6], "POOR") != 0 && strcmp(fields[6], "FAIR") != 0 &&
            strcmp(fields[6], "GOOD") != 0)
        {
            fclose(fp);
            return UTILS_ERROR_INVALID_ARGUMENT;
        }
        if (!viz_parse_double(fields[7], &errm) || errm < 0.0)
        {
            fclose(fp);
            return UTILS_ERROR_INVALID_ARGUMENT;
        }
    }

    fclose(fp);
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
