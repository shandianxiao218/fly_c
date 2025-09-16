#include "utils_time.h"

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define UTILS_TIME_SECONDS_PER_DAY 86400.0
#define UTILS_TIME_DEFAULT_GPS_MINUS_BDT 14
#define UTILS_TIME_MAX_ITERATIONS 5
#define UTILS_TIME_EPSILON 1e-9

typedef struct utils_leap_entry_t
{
    utils_time_point_t utc_start;
    int leap_seconds;
} utils_leap_entry_t;

static const utils_time_point_t k_gps_epoch = {1980, 1, 6, 0, 0, 0.0};
static const utils_leap_entry_t k_leap_table[] = {
    {{1980, 1, 6, 0, 0, 0.0}, 0},  {{1981, 7, 1, 0, 0, 0.0}, 1},  {{1982, 7, 1, 0, 0, 0.0}, 2},
    {{1983, 7, 1, 0, 0, 0.0}, 3},  {{1985, 7, 1, 0, 0, 0.0}, 4},  {{1988, 1, 1, 0, 0, 0.0}, 5},
    {{1990, 1, 1, 0, 0, 0.0}, 6},  {{1991, 1, 1, 0, 0, 0.0}, 7},  {{1992, 7, 1, 0, 0, 0.0}, 8},
    {{1993, 7, 1, 0, 0, 0.0}, 9},  {{1994, 7, 1, 0, 0, 0.0}, 10}, {{1996, 1, 1, 0, 0, 0.0}, 11},
    {{1997, 7, 1, 0, 0, 0.0}, 12}, {{1999, 1, 1, 0, 0, 0.0}, 13}, {{2006, 1, 1, 0, 0, 0.0}, 14},
    {{2009, 1, 1, 0, 0, 0.0}, 15}, {{2012, 7, 1, 0, 0, 0.0}, 16}, {{2015, 7, 1, 0, 0, 0.0}, 17},
    {{2017, 1, 1, 0, 0, 0.0}, 18}};
static const size_t k_leap_table_size = sizeof(k_leap_table) / sizeof(k_leap_table[0]);

static int utils_time_is_leap_year(int year)
{
    if (year % 400 == 0)
    {
        return 1;
    }
    if (year % 100 == 0)
    {
        return 0;
    }
    return (year % 4 == 0);
}

static int utils_time_days_in_month(int year, int month)
{
    static const int k_days_table[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month < 1 || month > 12)
    {
        return 0;
    }
    if (month == 2 && utils_time_is_leap_year(year))
    {
        return 29;
    }
    return k_days_table[month - 1];
}

static int utils_time_point_is_valid(const utils_time_point_t* point)
{
    if (point == NULL)
    {
        return 0;
    }

    if (point->month < 1 || point->month > 12)
    {
        return 0;
    }

    int day_limit = utils_time_days_in_month(point->year, point->month);
    if (point->day < 1 || point->day > day_limit)
    {
        return 0;
    }

    if (point->hour < 0 || point->hour > 23)
    {
        return 0;
    }
    if (point->minute < 0 || point->minute > 59)
    {
        return 0;
    }
    if (point->second < 0.0 || point->second >= 61.0)
    {
        return 0;
    }

    return 1;
}

static int64_t utils_time_date_to_jdn(int year, int month, int day)
{
    int a = (14 - month) / 12;
    int y = year + 4800 - a;
    int m = month + 12 * a - 3;
    int64_t jdn = (int64_t)day + (int64_t)((153 * m + 2) / 5) + (int64_t)(365 * y) +
                  (int64_t)(y / 4) - (int64_t)(y / 100) + (int64_t)(y / 400) - 32045;
    return jdn;
}

static void utils_time_jdn_to_date(int64_t jdn, int* year, int* month, int* day)
{
    int64_t l = jdn + 68569;
    int64_t n = (4 * l) / 146097;
    l = l - (146097 * n + 3) / 4;
    int64_t i = (4000 * (l + 1)) / 1461001;
    l = l - (1461 * i) / 4 + 31;
    int64_t j = (80 * l) / 2447;
    int64_t d = l - (2447 * j) / 80;
    l = j / 11;
    int64_t m = j + 2 - 12 * l;
    int64_t y = 100 * (n - 49) + i + l;

    if (year != NULL)
    {
        *year = (int)y;
    }
    if (month != NULL)
    {
        *month = (int)m;
    }
    if (day != NULL)
    {
        *day = (int)d;
    }
}

static double utils_time_point_to_seconds_since(const utils_time_point_t* point,
                                                const utils_time_point_t* epoch)
{
    int64_t jdn_point = utils_time_date_to_jdn(point->year, point->month, point->day);
    int64_t jdn_epoch = utils_time_date_to_jdn(epoch->year, epoch->month, epoch->day);
    int64_t days = jdn_point - jdn_epoch;

    double seconds = (double)days * UTILS_TIME_SECONDS_PER_DAY;
    double integral_seconds = (double)(point->hour * 3600 + point->minute * 60);
    double second_floor = floor(point->second);
    seconds += integral_seconds + second_floor + (point->second - second_floor);
    return seconds;
}

static void utils_time_seconds_to_point(double seconds, const utils_time_point_t* epoch,
                                        utils_time_point_t* out)
{
    double integer_part = 0.0;
    double fractional = modf(seconds, &integer_part);

    int64_t total_seconds = (int64_t)integer_part;
    if (seconds < 0.0 && fabs(fractional) > UTILS_TIME_EPSILON)
    {
        --total_seconds;
        fractional += 1.0;
    }

    int64_t days = 0;
    int64_t seconds_of_day = 0;
    if (total_seconds >= 0)
    {
        days = total_seconds / (int64_t)UTILS_TIME_SECONDS_PER_DAY;
        seconds_of_day = total_seconds % (int64_t)UTILS_TIME_SECONDS_PER_DAY;
    }
    else
    {
        days = -((-(total_seconds + 1)) / (int64_t)UTILS_TIME_SECONDS_PER_DAY) - 1;
        seconds_of_day = total_seconds - days * (int64_t)UTILS_TIME_SECONDS_PER_DAY;
    }

    if (seconds_of_day < 0)
    {
        seconds_of_day += (int64_t)UTILS_TIME_SECONDS_PER_DAY;
        --days;
    }

    int hour = (int)(seconds_of_day / 3600);
    int minute = (int)((seconds_of_day % 3600) / 60);
    int second = (int)(seconds_of_day % 60);
    double second_with_fraction = (double)second + fractional;

    if (second_with_fraction >= 60.0)
    {
        second_with_fraction -= 60.0;
        ++minute;
        if (minute >= 60)
        {
            minute = 0;
            ++hour;
            if (hour >= 24)
            {
                hour = 0;
                ++days;
            }
        }
    }

    int64_t epoch_jdn = utils_time_date_to_jdn(epoch->year, epoch->month, epoch->day);
    utils_time_jdn_to_date(epoch_jdn + days, &out->year, &out->month, &out->day);
    out->hour = hour;
    out->minute = minute;
    out->second = second_with_fraction;
}

static int utils_time_compare_points(const utils_time_point_t* left,
                                     const utils_time_point_t* right)
{
    if (left->year != right->year)
    {
        return (left->year > right->year) ? 1 : -1;
    }
    if (left->month != right->month)
    {
        return (left->month > right->month) ? 1 : -1;
    }
    if (left->day != right->day)
    {
        return (left->day > right->day) ? 1 : -1;
    }
    if (left->hour != right->hour)
    {
        return (left->hour > right->hour) ? 1 : -1;
    }
    if (left->minute != right->minute)
    {
        return (left->minute > right->minute) ? 1 : -1;
    }

    double delta = left->second - right->second;
    if (fabs(delta) <= UTILS_TIME_EPSILON)
    {
        return 0;
    }
    return (delta > 0.0) ? 1 : -1;
}

static utils_error_t utils_time_lookup_leap_seconds_table(const utils_time_point_t* utc_time,
                                                          int* leap_seconds)
{
    if (utc_time == NULL || leap_seconds == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    for (size_t i = k_leap_table_size; i > 0; --i)
    {
        const utils_leap_entry_t* entry = &k_leap_table[i - 1];
        if (utils_time_compare_points(utc_time, &entry->utc_start) >= 0)
        {
            *leap_seconds = entry->leap_seconds;
            return UTILS_ERROR_OK;
        }
    }

    *leap_seconds = 0;
    return UTILS_ERROR_OK;
}

void utils_time_context_init(utils_time_context_t* ctx)
{
    if (ctx == NULL)
    {
        return;
    }

    ctx->override_leap_seconds = -1;
    ctx->gpst_minus_bdt = UTILS_TIME_DEFAULT_GPS_MINUS_BDT;
}

static const utils_time_context_t* utils_time_resolve_context(const utils_time_context_t* ctx,
                                                              utils_time_context_t* storage)
{
    if (ctx != NULL)
    {
        return ctx;
    }

    utils_time_context_init(storage);
    return storage;
}

utils_error_t utils_time_get_leap_seconds(const utils_time_point_t* utc_time,
                                          const utils_time_context_t* ctx, int* leap_seconds)
{
    if (utc_time == NULL || leap_seconds == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    if (!utils_time_point_is_valid(utc_time))
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    if (ctx != NULL && ctx->override_leap_seconds >= 0)
    {
        *leap_seconds = ctx->override_leap_seconds;
        return UTILS_ERROR_OK;
    }

    return utils_time_lookup_leap_seconds_table(utc_time, leap_seconds);
}

static utils_error_t utils_time_get_leap_seconds_by_seconds(double utc_seconds,
                                                            const utils_time_context_t* ctx,
                                                            int* leap)
{
    utils_time_point_t candidate;
    utils_time_seconds_to_point(utc_seconds, &k_gps_epoch, &candidate);
    return utils_time_get_leap_seconds(&candidate, ctx, leap);
}

static double utils_time_get_gpst_minus_bdt(const utils_time_context_t* ctx)
{
    if (ctx == NULL || ctx->gpst_minus_bdt <= 0)
    {
        return UTILS_TIME_DEFAULT_GPS_MINUS_BDT;
    }
    return (double)ctx->gpst_minus_bdt;
}

static int utils_time_apply_leap_second_format(double utc_seconds, utils_time_point_t* out)
{
    for (size_t i = 1; i < k_leap_table_size; ++i)
    {
        double start_seconds =
            utils_time_point_to_seconds_since(&k_leap_table[i].utc_start, &k_gps_epoch);
        double leap_second_start = start_seconds - 1.0;
        if (utc_seconds >= leap_second_start && utc_seconds < start_seconds)
        {
            utils_time_seconds_to_point(start_seconds - 1.0, &k_gps_epoch, out);
            out->second = 60.0 + (utc_seconds - leap_second_start);
            return 1;
        }
    }

    return 0;
}

static double utils_time_convert_to_gpst_seconds(const utils_time_point_t* src,
                                                 utils_time_system_t system,
                                                 const utils_time_context_t* ctx)
{
    double base_seconds = utils_time_point_to_seconds_since(src, &k_gps_epoch);
    if (system == UTILS_TIME_SYSTEM_GPST)
    {
        return base_seconds;
    }

    if (system == UTILS_TIME_SYSTEM_UTC)
    {
        int leap = 0;
        if (utils_time_get_leap_seconds(src, ctx, &leap) != UTILS_ERROR_OK)
        {
            return NAN;
        }
        return base_seconds + (double)leap;
    }

    if (system == UTILS_TIME_SYSTEM_BDT)
    {
        double diff = utils_time_get_gpst_minus_bdt(ctx);
        return base_seconds + diff;
    }

    return NAN;
}

static double utils_time_gpst_seconds_to_utc_seconds(double gpst_seconds,
                                                     const utils_time_context_t* ctx)
{
    double utc_seconds = gpst_seconds;
    for (int i = 0; i < UTILS_TIME_MAX_ITERATIONS; ++i)
    {
        int leap = 0;
        if (utils_time_get_leap_seconds_by_seconds(utc_seconds, ctx, &leap) != UTILS_ERROR_OK)
        {
            break;
        }
        double new_utc = gpst_seconds - (double)leap;
        if (fabs(new_utc - utc_seconds) < UTILS_TIME_EPSILON)
        {
            utc_seconds = new_utc;
            break;
        }
        utc_seconds = new_utc;
    }
    return utc_seconds;
}

static utils_error_t utils_time_convert_from_gpst_seconds(double gpst_seconds,
                                                                 utils_time_system_t system,
                                                                 const utils_time_context_t* ctx,
                                                                 utils_time_point_t* dst)
{
    if (dst == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    if (system == UTILS_TIME_SYSTEM_GPST)
    {
        utils_time_seconds_to_point(gpst_seconds, &k_gps_epoch, dst);
        return UTILS_ERROR_OK;
    }

    if (system == UTILS_TIME_SYSTEM_UTC)
    {
        double utc_seconds = utils_time_gpst_seconds_to_utc_seconds(gpst_seconds, ctx);
        if (utils_time_apply_leap_second_format(utc_seconds, dst))
        {
            return UTILS_ERROR_OK;
        }
        utils_time_seconds_to_point(utc_seconds, &k_gps_epoch, dst);
        return UTILS_ERROR_OK;
    }

    if (system == UTILS_TIME_SYSTEM_BDT)
    {
        double diff = utils_time_get_gpst_minus_bdt(ctx);
        utils_time_seconds_to_point(gpst_seconds - diff, &k_gps_epoch, dst);
        return UTILS_ERROR_OK;
    }

    return UTILS_ERROR_INVALID_ARGUMENT;
}

utils_error_t utils_time_convert(const utils_time_point_t* src, utils_time_system_t src_system,
                                 utils_time_system_t dst_system, const utils_time_context_t* ctx,
                                 utils_time_point_t* dst)
{
    if (src == NULL || dst == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    if (!utils_time_point_is_valid(src))
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    *dst = *src;

    if (src_system == dst_system)
    {
        return UTILS_ERROR_OK;
    }

    utils_time_context_t local_context;
    const utils_time_context_t* effective_ctx = utils_time_resolve_context(ctx, &local_context);

    double gpst_seconds = utils_time_convert_to_gpst_seconds(src, src_system, effective_ctx);
    if (isnan(gpst_seconds))
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    utils_error_t status =
        utils_time_convert_from_gpst_seconds(gpst_seconds, dst_system, effective_ctx, dst);
    if (status != UTILS_ERROR_OK)
    {
        return status;
    }

    return UTILS_ERROR_OK;
}
