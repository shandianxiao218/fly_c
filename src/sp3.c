#include "sp3.h"

#include "utils_math.h"

#include <ctype.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static utils_error_t sp3_parse_epoch_line(const char* line, utils_time_point_t* epoch)
{
    if (line == NULL || epoch == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    int year = 0;
    int month = 0;
    int day = 0;
    int hour = 0;
    int minute = 0;
    double second = 0.0;
    if (sscanf(line + 1, "%d %d %d %d %d %lf", &year, &month, &day, &hour, &minute, &second) != 6)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    epoch->year = year;
    epoch->month = month;
    epoch->day = day;
    epoch->hour = hour;
    epoch->minute = minute;
    epoch->second = second;
    return UTILS_ERROR_OK;
}

static int sp3_match_satellite(char prefix, nav_system_t system)
{
    switch (prefix)
    {
    case 'G':
    case 'g':
        return system == NAV_SYSTEM_GPS;
    case 'C':
    case 'c':
        return system == NAV_SYSTEM_BDS;
    default:
        return 0;
    }
}

static const utils_time_point_t k_gps_epoch_sp3 = {1980, 1, 6, 0, 0, 0.0};
static const utils_time_point_t k_bdt_epoch_sp3 = {2006, 1, 1, 0, 0, 0.0};

static int64_t sp3_date_to_jdn(int year, int month, int day)
{
    int a = (14 - month) / 12;
    int y = year + 4800 - a;
    int m = month + 12 * a - 3;
    int64_t jdn = (int64_t)day + (int64_t)((153 * m + 2) / 5) + (int64_t)(365 * y) +
                  (int64_t)(y / 4) - (int64_t)(y / 100) + (int64_t)(y / 400) - 32045;
    return jdn;
}

static double sp3_seconds_since_epoch(const utils_time_point_t* point,
                                      const utils_time_point_t* epoch)
{
    int64_t jdn_point = sp3_date_to_jdn(point->year, point->month, point->day);
    int64_t jdn_epoch = sp3_date_to_jdn(epoch->year, epoch->month, epoch->day);
    double seconds_point =
        ((double)point->hour * 60.0 + (double)point->minute) * 60.0 + point->second;
    double seconds_epoch =
        ((double)epoch->hour * 60.0 + (double)epoch->minute) * 60.0 + epoch->second;
    double day_diff = (double)(jdn_point - jdn_epoch);
    return day_diff * 86400.0 + (seconds_point - seconds_epoch);
}

static utils_error_t sp3_convert_to_system(const utils_time_point_t* utc, nav_system_t system,
                                           utils_time_point_t* out)
{
    utils_time_context_t ctx;
    utils_time_context_init(&ctx);
    utils_time_system_t dst =
        (system == NAV_SYSTEM_BDS) ? UTILS_TIME_SYSTEM_BDT : UTILS_TIME_SYSTEM_GPST;
    return utils_time_convert(utc, UTILS_TIME_SYSTEM_UTC, dst, &ctx, out);
}

utils_error_t sp3_find_position(const char* file_path, nav_system_t system, int prn,
                                const utils_time_point_t* target_time, double position_ecef[3])
{
    if (file_path == NULL || target_time == NULL || position_ecef == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    if (file_path[0] == '\0')
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    FILE* fp = fopen(file_path, "r");
    if (fp == NULL)
    {
        return UTILS_ERROR_NOT_FOUND;
    }

    utils_time_point_t target_system_time;
    utils_error_t status = sp3_convert_to_system(target_time, system, &target_system_time);
    if (status != UTILS_ERROR_OK)
    {
        fclose(fp);
        return status;
    }

    const utils_time_point_t* epoch =
        (system == NAV_SYSTEM_BDS) ? &k_bdt_epoch_sp3 : &k_gps_epoch_sp3;
    double target_seconds = sp3_seconds_since_epoch(&target_system_time, epoch);

    utils_time_point_t current_epoch = {0};
    int found = 0;
    char line[256];
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (line[0] == '*')
        {
            if (sp3_parse_epoch_line(line, &current_epoch) != UTILS_ERROR_OK)
            {
                fclose(fp);
                return UTILS_ERROR_INVALID_ARGUMENT;
            }
            continue;
        }
        if (line[0] != 'P')
        {
            continue;
        }
        if (!sp3_match_satellite(line[1], system))
        {
            continue;
        }

        char prn_digits[4] = {line[2], line[3], '\0'};
        int record_prn = (int)strtol(prn_digits, NULL, 10);
        if (record_prn != prn)
        {
            continue;
        }

        double x_km = 0.0;
        double y_km = 0.0;
        double z_km = 0.0;
        if (sscanf(line + 4, "%lf %lf %lf", &x_km, &y_km, &z_km) != 3)
        {
            fclose(fp);
            return UTILS_ERROR_INVALID_ARGUMENT;
        }

        double epoch_seconds = sp3_seconds_since_epoch(&current_epoch, epoch);
        double diff = fabs(target_seconds - epoch_seconds);
        if (diff <= 1e-3)
        {
            position_ecef[0] = x_km * 1000.0;
            position_ecef[1] = y_km * 1000.0;
            position_ecef[2] = z_km * 1000.0;
            found = 1;
            break;
        }
    }

    fclose(fp);
    return found ? UTILS_ERROR_OK : UTILS_ERROR_NOT_FOUND;
}
