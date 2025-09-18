#include "nav.h"
#include "sp3.h"

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef NAV_PI
#define NAV_PI 3.14159265358979323846
#endif

#define NAV_SECONDS_PER_WEEK 604800.0
#define NAV_HALF_WEEK (NAV_SECONDS_PER_WEEK / 2.0)

static const utils_time_point_t k_nav_gpst_epoch = {1980, 1, 6, 0, 0, 0.0};
static const utils_time_point_t k_nav_bdt_epoch = {2006, 1, 1, 0, 0, 0.0};

/* 前向声明：时间包装到 ±半周内 */
static double nav_wrap_time(double tk);
static double nav_seconds_since_epoch(const utils_time_point_t* point, nav_system_t system);

static utils_error_t nav_parse_prn(const char* line, int* prn)
{
    if (line == NULL || prn == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    size_t length = strlen(line);
    if (length < 4U)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    char digits[4] = {0};
    digits[0] = line[1];
    digits[1] = line[2];
    digits[2] = line[3];

    *prn = (int)strtol(digits, NULL, 10);
    if (*prn <= 0)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    return UTILS_ERROR_OK;
}

static void nav_replace_d_with_e(char* buffer)
{
    if (buffer == NULL)
    {
        return;
    }

    for (char* cursor = buffer; *cursor != '\0'; ++cursor)
    {
        if (*cursor == 'D' || *cursor == 'd')
        {
            *cursor = 'E';
        }
    }
}

static void nav_zero_state(nav_satellite_state_t* state)
{
    if (state == NULL)
    {
        return;
    }

    state->prn = 0;
    memset(&state->epoch, 0, sizeof(state->epoch));
    memset(state->position_ecef, 0, sizeof(state->position_ecef));
    memset(state->velocity_ecef, 0, sizeof(state->velocity_ecef));
}

static utils_error_t nav_parse_line_values(const char* line, size_t expected, double* values)
{
    if (line == NULL || values == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    size_t len = strlen(line);
    while (len > 0U && (line[len - 1] == '\n' || line[len - 1] == '\r'))
    {
        --len;
    }

    const size_t field_width = 19U;
    size_t offset = 0U;
    if (len >= 4U && strncmp(line, "    ", 4U) == 0)
    {
        offset = 4U;
    }

    for (size_t i = 0; i < expected; ++i)
    {
        if (offset >= len)
        {
            return UTILS_ERROR_INVALID_ARGUMENT;
        }

        size_t end = offset + field_width;
        if (end > len)
        {
            if (i + 1U < expected)
            {
                return UTILS_ERROR_INVALID_ARGUMENT;
            }
            end = len;
        }

        size_t slice_length = end - offset;
        if (slice_length == 0U)
        {
            return UTILS_ERROR_INVALID_ARGUMENT;
        }

        char field[32];
        if (slice_length >= sizeof(field))
        {
            slice_length = sizeof(field) - 1U;
        }
        memcpy(field, line + offset, slice_length);
        field[slice_length] = '\0';
        nav_replace_d_with_e(field);

        char* trimmed = field;
        while (*trimmed == ' ')
        {
            ++trimmed;
        }
        if (*trimmed == '\0')
        {
            return UTILS_ERROR_INVALID_ARGUMENT;
        }

        char* parse_end = NULL;
        double value = strtod(trimmed, &parse_end);
        if (parse_end == trimmed)
        {
            return UTILS_ERROR_INVALID_ARGUMENT;
        }

        values[i] = value;
        offset += field_width;
    }

    return UTILS_ERROR_OK;
}

/*
 * 容错解析：至多提取 expected
 * 个字段，若不足则返回已解析个数，不视为错误。

 */
static size_t nav_try_parse_line_values(const char* line, size_t expected, double* values)
{
    if (line == NULL || values == NULL || expected == 0)
    {
        return 0;
    }

    size_t len = strlen(line);
    while (len > 0U && (line[len - 1] == '\n' || line[len - 1] == '\r'))
    {
        --len;
    }

    const size_t field_width = 19U;
    size_t offset = 0U;
    if (len >= 4U && strncmp(line, "    ", 4U) == 0)
    {
        offset = 4U;
    }

    size_t parsed = 0U;
    for (size_t i = 0; i < expected; ++i)
    {
        if (offset >= len)
        {
            break;
        }

        size_t end = offset + field_width;
        if (end > len)
        {
            end = len;
        }

        size_t slice_length = end - offset;
        if (slice_length == 0U)
        {
            break;
        }

        char field[32];
        if (slice_length >= sizeof(field))
        {
            slice_length = sizeof(field) - 1U;
        }
        memcpy(field, line + offset, slice_length);
        field[slice_length] = '\0';
        nav_replace_d_with_e(field);

        char* trimmed = field;
        while (*trimmed == ' ')
        {
            ++trimmed;
        }
        if (*trimmed == '\0')
        {
            break;
        }

        char* parse_end = NULL;
        double value = strtod(trimmed, &parse_end);
        if (parse_end == trimmed)
        {
            break;
        }
        values[parsed++] = value;
        offset += field_width;
    }

    return parsed;
}

/* 删除了未使用的 nav_find_first，避免系统歧义与编译告警 */

static const nav_ephemeris_t* nav_find_first_system(const nav_ephemeris_store_t* store,
                                                    nav_system_t system, int prn)
{
    if (store == NULL || store->entries == NULL)
    {
        return NULL;
    }

    for (size_t i = 0; i < store->count; ++i)
    {
        if (store->entries[i].system == system && store->entries[i].prn == prn)
        {
            return &store->entries[i];
        }
    }
    return NULL;
}

/* 根据“周内秒”选择最接近 toe 的广播星历块。*/
static const nav_ephemeris_t* nav_find_best_by_tow(const nav_ephemeris_store_t* store, int prn,
                                                   double t_week)
{
    if (store == NULL || store->entries == NULL)
    {
        return NULL;
    }
    const nav_ephemeris_t* best = NULL;
    double best_abs = 0.0;
    for (size_t i = 0; i < store->count; ++i)
    {
        const nav_ephemeris_t* eph = &store->entries[i];
        if (eph->prn != prn)
        {
            continue;
        }
        double dt = nav_wrap_time(t_week - eph->toe_seconds);
        double adt = fabs(dt);
        if (best == NULL || adt < best_abs)
        {
            best = eph;
            best_abs = adt;
        }
    }
    return best;
}

/* 按“系统+PRN”筛选，并选择与目标时刻最接近 toe 的广播星历 */
static const nav_ephemeris_t* nav_find_best_by_tow_system(const nav_ephemeris_store_t* store,
                                                          nav_system_t system, int prn,
                                                          double t_week, double t_abs)
{
    if (store == NULL || store->entries == NULL)
    {
        return NULL;
    }
    const nav_ephemeris_t* best = NULL;
    double best_abs = 0.0;
    double best_dt = 0.0;
    for (size_t i = 0; i < store->count; ++i)
    {
        const nav_ephemeris_t* eph = &store->entries[i];
        if (eph->system != system || eph->prn != prn)
        {
            continue;
        }
        double dt = nav_wrap_time(t_week - eph->toe_seconds);
        double adt = fabs(dt);
        /* 额外使用 epoch 绝对时间差作为优先级，降低跨周/跨日错选 */
        double eph_abs = nav_seconds_since_epoch(&eph->epoch, system);
        double d_epoch = fabs(t_abs - eph_abs);

        int better = 0;
        if (best == NULL)
        {
            better = 1;
        }
        else
        {
            double best_eph_abs = nav_seconds_since_epoch(&best->epoch, system);
            double best_d_epoch = fabs(t_abs - best_eph_abs);
            if (d_epoch + 1.0 < best_d_epoch) /* 1s 宽限，优先更近 epoch */
            {
                better = 1;
            }
            else if (fabs(d_epoch - best_d_epoch) <= 1.0)
            {
                /* epoch 距离接近时，比较 toe 差值 */
                if (adt < best_abs - 1e-6)
                {
                    better = 1;
                }
                else if (fabs(adt - best_abs) <= 1e-3)
                {
                    /* 再以是否为历史 toe 作为最终裁决，避免抖动 */
                    int cand_is_past = (dt >= 0.0);
                    int best_is_past = (best_dt >= 0.0);
                    if (cand_is_past && !best_is_past)
                    {
                        better = 1;
                    }
                }
            }
        }
        if (better)
        {
            best = eph;
            best_abs = adt;
            best_dt = dt;
            continue;
        }
    }
    return best;
}

static utils_time_system_t nav_resolve_time_system(nav_system_t system)
{
    return (system == NAV_SYSTEM_BDS) ? UTILS_TIME_SYSTEM_BDT : UTILS_TIME_SYSTEM_GPST;
}

static const utils_time_point_t* nav_resolve_epoch(nav_system_t system)
{
    return (system == NAV_SYSTEM_BDS) ? &k_nav_bdt_epoch : &k_nav_gpst_epoch;
}

static double nav_gravitational_constant(nav_system_t system)
{
    return (system == NAV_SYSTEM_BDS) ? 3.986004418e14 : 3.986005000e14;
}

static double nav_earth_rotation_rate(nav_system_t system)
{
    return (system == NAV_SYSTEM_BDS) ? 7.292115000e-5 : 7.2921151467e-5;
}

/*
 * 轨道类型判定：
 * - 以半长轴区分 MEO (~26,560 km) 与 IGSO/GEO (~42,164 km)
 * -
 * 以倾角区分 GEO（接近 0°）与 IGSO（约 55°）
 *
 * 数值来源：系统常识与公开资料，阈值取宽松范围确保鲁棒性。

 */
nav_orbit_type_t nav_detect_orbit_type(const nav_ephemeris_t* eph)
{
    if (eph == NULL)
    {
        return NAV_ORBIT_MEO;
    }

    /* 非 BDS 系统按 MEO 处理 */
    if (eph->system != NAV_SYSTEM_BDS)
    {
        return NAV_ORBIT_MEO;
    }

    /* 优先采用已知 BDS PRN 映射（更稳健）：
     * - GEO: C01, C02, C03
     * - IGSO: C06–C10
     * 其他按启发式判断。
     */
    if (eph->prn == 1 || eph->prn == 2 || eph->prn == 3)
    {
        return NAV_ORBIT_GEO;
    }
    if (eph->prn >= 6 && eph->prn <= 10)
    {
        return NAV_ORBIT_IGSO;
    }

    double a = eph->sqrt_a * eph->sqrt_a; /* 单位：米 */
    double inc = eph->inclination;        /* 单位：弧度 */

    /* 半长轴阈值（米） */
    const double A_MEO_MAX = 3.5e7; /* 高于此值趋向 24h 轨道（IGSO/GEO） */
    const double INC_GEO = 5.0 * (NAV_PI / 180.0);
    const double INC_IGSO = 40.0 * (NAV_PI / 180.0); /* 介于 40°~70° 视作 IGSO */

    if (a > A_MEO_MAX)
    {
        if (fabs(inc) <= INC_GEO)
        {
            return NAV_ORBIT_GEO;
        }
        if (fabs(inc) >= INC_IGSO)
        {
            return NAV_ORBIT_IGSO;
        }
        /* 默认按 IGSO 处理 */
        return NAV_ORBIT_IGSO;
    }

    return NAV_ORBIT_MEO;
}

static int64_t nav_date_to_jdn(int year, int month, int day)
{
    int a = (14 - month) / 12;
    int y = year + 4800 - a;
    int m = month + 12 * a - 3;
    int64_t jdn = (int64_t)day + (int64_t)((153 * m + 2) / 5) + (int64_t)(365 * y) +
                  (int64_t)(y / 4) - (int64_t)(y / 100) + (int64_t)(y / 400) - 32045;
    return jdn;
}

static double nav_seconds_of_day(const utils_time_point_t* point)
{
    return ((double)point->hour * 60.0 + (double)point->minute) * 60.0 + point->second;
}

static double nav_seconds_since_epoch(const utils_time_point_t* point, nav_system_t system)
{
    const utils_time_point_t* epoch = nav_resolve_epoch(system);
    int64_t jdn_point = nav_date_to_jdn(point->year, point->month, point->day);
    int64_t jdn_epoch = nav_date_to_jdn(epoch->year, epoch->month, epoch->day);
    double day_diff = (double)(jdn_point - jdn_epoch);
    return day_diff * 86400.0 + nav_seconds_of_day(point) - nav_seconds_of_day(epoch);
}

static double nav_wrap_time(double tk)
{
    while (tk > NAV_HALF_WEEK)
    {
        tk -= NAV_SECONDS_PER_WEEK;
    }
    while (tk < -NAV_HALF_WEEK)
    {
        tk += NAV_SECONDS_PER_WEEK;
    }
    return tk;
}

static double nav_solve_kepler(double mean_anomaly, double eccentricity)
{
    double eccentric = mean_anomaly;
    for (int i = 0; i < 15; ++i)
    {
        double sin_e = sin(eccentric);
        double cos_e = cos(eccentric);
        double delta =
            (eccentric - eccentricity * sin_e - mean_anomaly) / (1.0 - eccentricity * cos_e);
        eccentric -= delta;
        if (fabs(delta) < 1e-12)
        {
            break;
        }
    }
    return eccentric;
}

/* 角度归一化到 [-pi, pi] 范围，提升数值稳定性 */
static double nav_wrap_angle(double x)
{
    while (x > NAV_PI)
    {
        x -= 2.0 * NAV_PI;
    }
    while (x < -NAV_PI)
    {
        x += 2.0 * NAV_PI;
    }
    return x;
}

static void nav_compute_position(const nav_ephemeris_t* eph, double tk, double mu,
                                 double earth_rate, double position[3])
{
    double a = eph->sqrt_a * eph->sqrt_a;
    double n0 = sqrt(mu / (a * a * a));
    double n = n0 + eph->delta_n;
    double mean_anomaly = eph->mean_anomaly + n * tk;
    double eccentric_anomaly = nav_solve_kepler(mean_anomaly, eph->eccentricity);

    double sin_e = sin(eccentric_anomaly);
    double cos_e = cos(eccentric_anomaly);
    double sqrt_one_minus_e2 = sqrt(1.0 - eph->eccentricity * eph->eccentricity);
    double true_anomaly = atan2(sqrt_one_minus_e2 * sin_e, cos_e - eph->eccentricity);

    double argument_of_latitude = true_anomaly + eph->argument_of_perigee;
    double sin2u = sin(2.0 * argument_of_latitude);
    double cos2u = cos(2.0 * argument_of_latitude);

    double du = eph->cuc * cos2u + eph->cus * sin2u;
    double dr = eph->crc * cos2u + eph->crs * sin2u;
    double di = eph->cic * cos2u + eph->cis * sin2u;

    double u = argument_of_latitude + du;
    double r = a * (1.0 - eph->eccentricity * cos_e) + dr;
    double inclination = eph->inclination + di + eph->idot * tk;

    double x_orb = r * cos(u);
    double y_orb = r * sin(u);

    double omega =
        eph->omega_zero + (eph->omega_dot - earth_rate) * tk - earth_rate * eph->toe_seconds;
    double cos_omega = cos(omega);
    double sin_omega = sin(omega);
    double cos_i = cos(inclination);
    double sin_i = sin(inclination);

    position[0] = x_orb * cos_omega - y_orb * cos_i * sin_omega;
    position[1] = x_orb * sin_omega + y_orb * cos_i * cos_omega;
    position[2] = y_orb * sin_i;
}

/*
 * BDS 专用分支（占位）：后续可在 GEO/IGSO 模式下引入更精细的项。
 *
 * 当前实现复用通用公式，确保数值一致性与测试稳定。
 */
static void nav_compute_position_bds(const nav_ephemeris_t* eph, double tk, double mu,
                                     double earth_rate, nav_orbit_type_t orbit_type,
                                     double position[3])
{
    /* 通用轨道根数计算，与 GPS 类似 */
    double a = eph->sqrt_a * eph->sqrt_a;
    double n0 = sqrt(mu / (a * a * a));
    double n = n0 + eph->delta_n;
    double mean_anomaly = eph->mean_anomaly + n * tk;
    double E = nav_solve_kepler(mean_anomaly, eph->eccentricity);

    double sin_e = sin(E);
    double cos_e = cos(E);
    double sqrt_one_minus_e2 = sqrt(1.0 - eph->eccentricity * eph->eccentricity);
    double true_anomaly = atan2(sqrt_one_minus_e2 * sin_e, cos_e - eph->eccentricity);

    double u0 = nav_wrap_angle(true_anomaly + eph->argument_of_perigee);
    double sin2u = sin(2.0 * u0);
    double cos2u = cos(2.0 * u0);

    double du = eph->cuc * cos2u + eph->cus * sin2u;
    double dr = eph->crc * cos2u + eph->crs * sin2u;
    double di = eph->cic * cos2u + eph->cis * sin2u;

    double u = u0 + du;
    double r = a * (1.0 - eph->eccentricity * cos_e) + dr;

    /* 倾角小角度稳定：GEO 近 0°，避免 sin/cos 数值不稳定 */
    double incl = eph->inclination + di + eph->idot * tk;
    incl = nav_wrap_angle(incl);
    double sin_i;
    double cos_i;
    if (orbit_type == NAV_ORBIT_GEO && fabs(incl) < 1e-6)
    {
        /* 近似：sin(i)≈i, cos(i)≈1 - i^2/2 */
        sin_i = incl;
        cos_i = 1.0 - 0.5 * incl * incl;
    }
    else
    {
        sin_i = sin(incl);
        cos_i = cos(incl);
    }

    double x_orb = r * cos(u);
    double y_orb = r * sin(u);

    /* RAAN 更新项：等价形式 Ω = Ω0 + (Ωdot - ωe)*tk - ωe*toe */
    double omega = nav_wrap_angle(eph->omega_zero + (eph->omega_dot - earth_rate) * tk -
                                  earth_rate * eph->toe_seconds);
    double cos_omega = cos(omega);
    double sin_omega = sin(omega);

    position[0] = x_orb * cos_omega - y_orb * cos_i * sin_omega;
    position[1] = x_orb * sin_omega + y_orb * cos_i * cos_omega;
    position[2] = y_orb * sin_i;
}

utils_error_t nav_ephemeris_store_init(nav_ephemeris_store_t* store, nav_ephemeris_t* buffer,
                                       size_t capacity)
{
    if (store == NULL || buffer == NULL || capacity == 0)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    store->entries = buffer;
    store->capacity = capacity;
    store->count = 0U;
    return UTILS_ERROR_OK;
}

utils_error_t nav_ephemeris_store_reset(nav_ephemeris_store_t* store)
{
    if (store == NULL || store->entries == NULL || store->capacity == 0)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    store->count = 0U;
    return UTILS_ERROR_OK;
}

utils_error_t nav_load_broadcast_ephemeris(const char* file_path, nav_ephemeris_store_t* store)
{
    if (file_path == NULL || store == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    if (store->entries == NULL || store->capacity == 0)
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

    store->count = 0U;
    char line[256];
    int header_done = 0;

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (!header_done)
        {
            if (strstr(line, "END OF HEADER") != NULL)
            {
                header_done = 1;
            }
            continue;
        }

        if (line[0] == '\0' || line[0] == '\n' || line[0] == '\r')
        {
            continue;
        }

        char record[8][256];
        strncpy(record[0], line, sizeof(record[0]) - 1);
        record[0][sizeof(record[0]) - 1] = '\0';

        for (size_t idx = 1; idx < 8; ++idx)
        {
            if (fgets(record[idx], sizeof(record[idx]), fp) == NULL)
            {
                fclose(fp);
                return UTILS_ERROR_INVALID_ARGUMENT;
            }
        }

        if (record[0][0] != 'G' && record[0][0] != 'C')
        {
            continue;
        }

        if (store->count >= store->capacity)
        {
            fclose(fp);
            return UTILS_ERROR_OUT_OF_RANGE;
        }

        nav_ephemeris_t* eph = &store->entries[store->count];
        memset(eph, 0, sizeof(*eph));

        int prn = 0;
        utils_error_t status = nav_parse_prn(record[0], &prn);
        if (status != UTILS_ERROR_OK)
        {
            fclose(fp);
            return status;
        }

        eph->prn = prn;
        eph->system = (record[0][0] == 'C') ? NAV_SYSTEM_BDS : NAV_SYSTEM_GPS;

        char header_line[256];
        strncpy(header_line, record[0], sizeof(header_line) - 1);
        header_line[sizeof(header_line) - 1] = '\0';
        nav_replace_d_with_e(header_line);

        int year = 0;
        int month = 0;
        int day = 0;
        int hour = 0;
        int minute = 0;
        double second = 0.0;
        double af0 = 0.0;
        double af1 = 0.0;
        double af2 = 0.0;
        int bad = 0;
        if (sscanf(header_line + 3, "%d %d %d %d %d %lf %lf %lf %lf", &year, &month, &day, &hour,
                   &minute, &second, &af0, &af1, &af2) != 9)
        {
            bad = 1;
        }
        eph->epoch.year = year;
        eph->epoch.month = month;
        eph->epoch.day = day;
        eph->epoch.hour = hour;
        eph->epoch.minute = minute;
        eph->epoch.second = second;
        eph->af0 = af0;
        eph->af1 = af1;
        eph->af2 = af2;

        double values[4];

        status = nav_parse_line_values(record[1], 4, values);
        if (status != UTILS_ERROR_OK)
        {
            bad = 1;
        }
        else
        {
            eph->iode = values[0];
            eph->crs = values[1];
            eph->delta_n = values[2];
            eph->mean_anomaly = values[3];
        }

        status = nav_parse_line_values(record[2], 4, values);
        if (status != UTILS_ERROR_OK)
        {
            bad = 1;
        }
        else
        {
            eph->cuc = values[0];
            eph->eccentricity = values[1];
            eph->cus = values[2];
            eph->sqrt_a = values[3];
        }

        status = nav_parse_line_values(record[3], 4, values);
        if (status != UTILS_ERROR_OK)
        {
            bad = 1;
        }
        else
        {
            eph->toe_seconds = values[0];
            eph->cic = values[1];
            eph->omega_zero = values[2];
            eph->cis = values[3];
        }

        status = nav_parse_line_values(record[4], 4, values);
        if (status != UTILS_ERROR_OK)
        {
            bad = 1;
        }
        else
        {
            eph->inclination = values[0];
            eph->crc = values[1];
            eph->argument_of_perigee = values[2];
            eph->omega_dot = values[3];
        }

        status = nav_parse_line_values(record[5], 4, values);
        if (status != UTILS_ERROR_OK)
        {
            bad = 1;
        }
        else
        {
            eph->idot = values[0];
            eph->week = 0;
        }

        size_t parsed = nav_try_parse_line_values(record[6], 4, values);
        if (parsed >= 3)
        {
            eph->tgd1 = values[2];
        }
        parsed = nav_try_parse_line_values(record[7], 4, values);
        if (parsed >= 1)
        {
            eph->tgd2 = values[0];
        }

        if (bad)
        {
            /* 跳过损坏记录 */
            continue;
        }

        ++store->count;
    }

    fclose(fp);
    return (store->count > 0U) ? UTILS_ERROR_OK : UTILS_ERROR_NOT_FOUND;
}

utils_error_t nav_propagate_satellite(const nav_ephemeris_store_t* store, nav_system_t system,
                                      int prn, const utils_time_point_t* target_time,
                                      nav_satellite_state_t* state)
{
    if (store == NULL || target_time == NULL || state == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    if (store->entries == NULL || store->count == 0)
    {
        nav_zero_state(state);
        return UTILS_ERROR_NOT_FOUND;
    }

    /* 负 PRN 表示强制选择 BDS 系统；正 PRN 维持自动选择（可能存在同号跨系统歧义） */
    int force_bds = (system == NAV_SYSTEM_BDS) ? 1 : 0;
    if (prn < 0)
    {
        nav_zero_state(state);
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    const nav_ephemeris_t* first = NULL;
    if (force_bds)
    {
        first = nav_find_first_system(store, NAV_SYSTEM_BDS, prn);
    }
    else
    {
        const nav_ephemeris_t* first_g = nav_find_first_system(store, NAV_SYSTEM_GPS, prn);
        const nav_ephemeris_t* first_c = nav_find_first_system(store, NAV_SYSTEM_BDS, prn);
        if (first_g != NULL && first_c != NULL)
        {
            /* 跨系统同号：默认优先 GPS（如需 BDS 请传入负 PRN） */
            first = first_g;
        }
        else if (first_g != NULL)
        {
            first = first_g;
        }
        else if (first_c != NULL)
        {
            first = first_c;
        }
        else
        {
            first = NULL;
        }
    }
    if (first == NULL)
    {
        nav_zero_state(state);
        return UTILS_ERROR_NOT_FOUND;
    }

    if (first->sqrt_a <= 0.0)
    {
        nav_zero_state(state);
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    utils_time_context_t ctx;
    utils_time_context_init(&ctx);

    utils_time_point_t system_time;
    utils_error_t status = utils_time_convert(target_time, UTILS_TIME_SYSTEM_UTC,
                                              nav_resolve_time_system(first->system), &ctx,
                                              &system_time);
    if (status != UTILS_ERROR_OK)
    {
        nav_zero_state(state);
        return status;
    }

    double t_abs = nav_seconds_since_epoch(&system_time, first->system);
    double t_week = fmod(t_abs, NAV_SECONDS_PER_WEEK);
    if (t_week < 0.0)
    {
        t_week += NAV_SECONDS_PER_WEEK;
    }
    const nav_ephemeris_t* eph = NULL;
    if (force_bds)
    {
        eph = nav_find_best_by_tow_system(store, system, prn, t_week, t_abs);
    }
    else
    {
        /* use explicit system */
        eph = nav_find_best_by_tow_system(store, system, prn, t_week, t_abs);
        if (0 && eph == NULL)
        {
            /* 兜底：仍尝试按 PRN 全局最近 toe */
            eph = nav_find_best_by_tow(store, prn, t_week);
        }
    }
    if (eph == NULL)
    {
        nav_zero_state(state);
        return UTILS_ERROR_NOT_FOUND;
    }
    double tk = nav_wrap_time(t_week - eph->toe_seconds);

    double mu = nav_gravitational_constant(eph->system);
    double earth_rate = nav_earth_rotation_rate(eph->system);

    double position[3];
    if (eph->system == NAV_SYSTEM_BDS)
    {
        nav_orbit_type_t type = nav_detect_orbit_type(eph);
        nav_compute_position_bds(eph, tk, mu, earth_rate, type, position);
    }
    else
    {
        nav_compute_position(eph, tk, mu, earth_rate, position);
    }

    /* 数值微分计算速度：与位置一致地选择BDS专用或通用公式，避免GEO/IGSO在近零倾角时的数值不稳定 */
    double dt = 1.0;
    double forward[3];
    double backward[3];
    if (eph->system == NAV_SYSTEM_BDS)
    {
        nav_orbit_type_t type = nav_detect_orbit_type(eph);
        nav_compute_position_bds(eph, tk + dt, mu, earth_rate, type, forward);
        nav_compute_position_bds(eph, tk - dt, mu, earth_rate, type, backward);
    }
    else
    {
        nav_compute_position(eph, tk + dt, mu, earth_rate, forward);
        nav_compute_position(eph, tk - dt, mu, earth_rate, backward);
    }

    nav_zero_state(state);
    state->prn = prn;
    state->epoch = *target_time;
    for (int i = 0; i < 3; ++i)
    {
        state->position_ecef[i] = position[i];
        state->velocity_ecef[i] = (forward[i] - backward[i]) / (2.0 * dt);
    }

    return UTILS_ERROR_OK;
}

/* 已合并 nav_propagate_satellite2 能力至 nav_propagate_satellite（通过负 PRN 强制 BDS） */

utils_error_t nav_compare_with_sp3(const nav_ephemeris_store_t* store, nav_system_t system, int prn,
                                   const utils_time_point_t* target_time, const char* sp3_file_path,
                                   double* distance_m)
{
    if (store == NULL || target_time == NULL || sp3_file_path == NULL || distance_m == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    const nav_ephemeris_t* eph = nav_find_first_system(store, system, prn);
    if (eph == NULL)
    {
        return UTILS_ERROR_NOT_FOUND;
    }

    nav_satellite_state_t state;
    utils_error_t status = nav_propagate_satellite(store, system, prn, target_time, &state);
    if (status != UTILS_ERROR_OK)
    {
        return status;
    }

    double sp3_position[3];
    status = sp3_find_position(sp3_file_path, system, prn, target_time, sp3_position);
    if (status != UTILS_ERROR_OK)
    {
        return status;
    }

    double dx = state.position_ecef[0] - sp3_position[0];
    double dy = state.position_ecef[1] - sp3_position[1];
    double dz = state.position_ecef[2] - sp3_position[2];
    *distance_m = sqrt(dx * dx + dy * dy + dz * dz);

    return UTILS_ERROR_OK;
}

