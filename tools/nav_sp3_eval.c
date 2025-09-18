#include "nav.h"
#include "sp3.h"
#include "utils_time.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct stat_accum_t {
    double *errs;
    size_t n;
    size_t cap;
    double sum;
    double sum2;
    double maxv;
} stat_accum_t;

static void stat_init(stat_accum_t *s)
{
    s->errs = NULL;
    s->n = 0;
    s->cap = 0;
    s->sum = 0.0;
    s->sum2 = 0.0;
    s->maxv = 0.0;
}

static void stat_add(stat_accum_t *s, double v)
{
    if (s->n == s->cap)
    {
        size_t newcap = (s->cap == 0) ? 1024 : s->cap * 2;
        double *p = (double *)realloc(s->errs, newcap * sizeof(double));
        if (!p)
        {
            return;
        }
        s->errs = p;
        s->cap = newcap;
    }
    s->errs[s->n++] = v;
    s->sum += v;
    s->sum2 += v * v;
    if (v > s->maxv)
        s->maxv = v;
}

static int dblcmp(const void *a, const void *b)
{
    const double da = *(const double *)a;
    const double db = *(const double *)b;
    return (da < db) ? -1 : (da > db);
}

static void stat_finalize(stat_accum_t *s, double *mean, double *rms, double *median, double *p95,
                          double *maxv)
{
    if (s->n == 0)
    {
        *mean = *rms = *median = *p95 = *maxv = NAN;
        return;
    }
    *mean = s->sum / (double)s->n;
    *rms = sqrt(s->sum2 / (double)s->n);
    qsort(s->errs, s->n, sizeof(double), dblcmp);
    *median = s->errs[s->n / 2];
    size_t idx95 = (size_t)(0.95 * (double)(s->n - 1));
    *p95 = s->errs[idx95];
    *maxv = s->maxv;
}

static int parse_sp3_epoch(const char *line, utils_time_point_t *epoch)
{
    int y = 0, m = 0, d = 0, hh = 0, mm = 0;
    double ss = 0.0;
    if (sscanf(line + 1, "%d %d %d %d %d %lf", &y, &m, &d, &hh, &mm, &ss) != 6)
        return 0;
    epoch->year = y;
    epoch->month = m;
    epoch->day = d;
    epoch->hour = hh;
    epoch->minute = mm;
    epoch->second = ss;
    return 1;
}

int main(int argc, char **argv)
{
    const char *rinex = (argc > 1) ? argv[1] : "data/BRDC00IGS_R_20252510000_01D_MN.rnx";
    const char *sp3 = (argc > 2) ? argv[2] : "data/IGS3OPSRTS_20252510000_01D_30S_ORB.SP3";

    nav_ephemeris_t *buf = (nav_ephemeris_t *)calloc(20000, sizeof(nav_ephemeris_t));
    if (!buf)
    {
        fprintf(stderr, "alloc failed\n");
        return 2;
    }

    nav_ephemeris_store_t store;
    if (nav_ephemeris_store_init(&store, buf, 20000) != UTILS_ERROR_OK)
    {
        fprintf(stderr, "store init failed\n");
        return 2;
    }
    utils_error_t st = nav_load_broadcast_ephemeris(rinex, &store);
    if (st != UTILS_ERROR_OK)
    {
        fprintf(stderr, "warn: load rinex returned %d, continuing with count=%zu\n", (int)st,
                store.count);
        if (store.count == 0)
            return 2;
    }

    FILE *fp = fopen(sp3, "r");
    if (!fp)
    {
        fprintf(stderr, "open sp3 failed\n");
        return 2;
    }

    char line[256];
    utils_time_point_t gpst_epoch = {0};
    utils_time_point_t utc_epoch = {0};
    utils_time_context_t ctx;
    utils_time_context_init(&ctx);

    size_t records = 0, matched = 0, skipped = 0;
    size_t skipped_invalid_arg = 0, skipped_not_found = 0, skipped_other = 0;
    stat_accum_t stats_all, stats_gps, stats_bds;
    stat_init(&stats_all);
    stat_init(&stats_gps);
    stat_init(&stats_bds);

    /* 记录BDS最差的若干样本，便于排查离群 */
    typedef struct worst_rec_t {
        double err;
        int prn;
        utils_time_point_t epoch_gpst;
    } worst_rec_t;
    worst_rec_t worst[8];
    for (int i = 0; i < 8; ++i)
    {
        worst[i].err = -1.0;
        worst[i].prn = 0;
        memset(&worst[i].epoch_gpst, 0, sizeof(worst[i].epoch_gpst));
    }

    while (fgets(line, sizeof(line), fp))
    {
        if (line[0] == '*')
        {
            if (!parse_sp3_epoch(line, &gpst_epoch))
            {
                fclose(fp);
                fprintf(stderr, "bad epoch line\n");
                return 3;
            }
            if (utils_time_convert(&gpst_epoch, UTILS_TIME_SYSTEM_GPST, UTILS_TIME_SYSTEM_UTC, &ctx,
                                   &utc_epoch) != UTILS_ERROR_OK)
            {
                fclose(fp);
                fprintf(stderr, "time convert failed\n");
                return 3;
            }
            continue;
        }
        if (line[0] != 'P')
            continue;

        char sys = line[1];
        if (sys != 'G' && sys != 'C')
            continue;

        int prn = (int)strtol((const char[]){line[2], line[3], '\0'}, NULL, 10);
        double x_km = 0.0, y_km = 0.0, z_km = 0.0;
        if (sscanf(line + 4, "%lf %lf %lf", &x_km, &y_km, &z_km) != 3)
            continue;

        double sp3_pos[3] = {x_km * 1000.0, y_km * 1000.0, z_km * 1000.0};

        nav_satellite_state_t state;
        /* 统一使用 nav_propagate_satellite，由星历系统字段区分 GPS/BDS */
        /* 合并接口后，采用 负PRN=强制BDS的约定避免跨系统 PRN 冲突 */
        nav_system_t sys_enum = (sys == 'C') ? NAV_SYSTEM_BDS : NAV_SYSTEM_GPS;
        utils_error_t pst = nav_propagate_satellite(&store, sys_enum, prn, &utc_epoch, &state);
        ++records;
        if (pst != UTILS_ERROR_OK)
        {
            ++skipped;
            if (pst == UTILS_ERROR_INVALID_ARGUMENT)
                ++skipped_invalid_arg;
            else if (pst == UTILS_ERROR_NOT_FOUND)
                ++skipped_not_found;
            else
                ++skipped_other;
            continue;
        }

        double dx = state.position_ecef[0] - sp3_pos[0];
        double dy = state.position_ecef[1] - sp3_pos[1];
        double dz = state.position_ecef[2] - sp3_pos[2];
        double err = sqrt(dx * dx + dy * dy + dz * dz);
        stat_add(&stats_all, err);
        if (sys == 'G')
            stat_add(&stats_gps, err);
        else
        {
            stat_add(&stats_bds, err);
            /* 维护最差表（小顶堆的简化：线性插入） */
            int idx = -1;
            double minerr = 1e99;
            for (int k = 0; k < 8; ++k)
            {
                double e = worst[k].err;
                if (e < 0.0)
                {
                    idx = k;
                    break;
                }
                if (e < minerr)
                {
                    minerr = e;
                    idx = k;
                }
            }
            if (idx >= 0 && err > worst[idx].err)
            {
                worst[idx].err = err;
                worst[idx].prn = prn;
                worst[idx].epoch_gpst = gpst_epoch;
            }
        }
        ++matched;
    }

    fclose(fp);

    double mean, rms, median, p95, maxv;
    double mean_g, rms_g, median_g, p95_g, maxv_g;
    double mean_c, rms_c, median_c, p95_c, maxv_c;
    stat_finalize(&stats_all, &mean, &rms, &median, &p95, &maxv);
    stat_finalize(&stats_gps, &mean_g, &rms_g, &median_g, &p95_g, &maxv_g);
    stat_finalize(&stats_bds, &mean_c, &rms_c, &median_c, &p95_c, &maxv_c);

    printf("File RINEX: %s\n", rinex);
    printf("File SP3  : %s\n", sp3);
    printf("Total pairs: %zu, matched: %zu, skipped: %zu\n", records, matched, skipped);
    if (skipped > 0)
    {
        printf("  - skipped_not_found=%zu  skipped_invalid_arg=%zu  skipped_other=%zu\n",
               skipped_not_found, skipped_invalid_arg, skipped_other);
    }
    if (matched > 0)
    {
        printf("ALL  mean=%.3f m  rms=%.3f m  median=%.3f m  p95=%.3f m  max=%.3f m  (N=%zu)\n",
               mean, rms, median, p95, maxv, stats_all.n);
        printf("GPS  mean=%.3f m  rms=%.3f m  median=%.3f m  p95=%.3f m  max=%.3f m  (N=%zu)\n",
               mean_g, rms_g, median_g, p95_g, maxv_g, stats_gps.n);
        printf("BDS  mean=%.3f m  rms=%.3f m  median=%.3f m  p95=%.3f m  max=%.3f m  (N=%zu)\n",
               mean_c, rms_c, median_c, p95_c, maxv_c, stats_bds.n);
        /* 输出最差样本，助于定位是否集中在某PRN/时段（如周界附近） */
        printf("BDS worst samples:\n");
        for (int k = 0; k < 8; ++k)
        {
            if (worst[k].err > 0.0)
            {
                utils_time_point_t e = worst[k].epoch_gpst;
                printf("  C%02d @ %04d-%02d-%02d %02d:%02d:%06.3f => %.3f m\n", worst[k].prn, e.year,
                       e.month, e.day, e.hour, e.minute, e.second, worst[k].err);
            }
        }
    }

    free(stats_all.errs);
    free(stats_gps.errs);
    free(stats_bds.errs);
    free(buf);
    return 0;
}
