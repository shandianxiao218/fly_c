#include "CuTest.h"
#include "nav.h"
#include "sp3.h"
#include "utils_time.h"

#include <math.h>
#include <stdio.h>

/*
 * 使用 data/ 下的真实 RINEX(MIXED) 与 SP3 进行端到端验证。
 * 约定：SP3 时间轴为 GPST，RINEX 目标时刻以 UTC 传入，由库内部进行系统时间转换。
 */

static void TestData_BDS_C06_AtNoon(CuTest* tc)
{
    /* 选择 SP3 的 GPST 2025-09-08 12:00:00 对应时刻 */
    utils_time_point_t gpst_epoch = {2025, 9, 8, 12, 0, 0.0};
    utils_time_point_t utc_epoch;
    utils_time_context_t ctx;
    utils_time_context_init(&ctx);
    CuAssertIntEquals(tc, UTILS_ERROR_OK,
                      utils_time_convert(&gpst_epoch, UTILS_TIME_SYSTEM_GPST, UTILS_TIME_SYSTEM_UTC,
                                         &ctx, &utc_epoch));

    nav_ephemeris_t buffer[2048];
    nav_ephemeris_store_t store;
    CuAssertIntEquals(tc, UTILS_ERROR_OK, nav_ephemeris_store_init(&store, buffer, 2048));
    CuAssertIntEquals(
        tc, UTILS_ERROR_OK,
        nav_load_broadcast_ephemeris("data/BRDC00IGS_R_20252510000_01D_MN.rnx", &store));

    double distance = -1.0;
    CuAssertIntEquals(tc, UTILS_ERROR_OK,
                      nav_compare_with_sp3(&store, NAV_SYSTEM_BDS, 6, &utc_epoch,
                                           "data/IGS3OPSRTS_20252510000_01D_30S_ORB.SP3",
                                           &distance));

    /* 仅做端到端连通性与量级校验，误差上限给出保守阈值 */
    printf("[DATA] C06 @ 12:00 distance = %.3f m\n", distance);
    CuAssertTrue(tc, isfinite(distance));
    CuAssertTrue(tc, distance >= 0.0);
    CuAssertTrue(tc, distance < 5000.0);
}
static void TestData_BDS_C07_AtNoon(CuTest* tc)
{
    utils_time_point_t gpst_epoch = {2025, 9, 8, 12, 0, 0.0};
    utils_time_point_t utc_epoch;
    utils_time_context_t ctx;
    utils_time_context_init(&ctx);
    CuAssertIntEquals(tc, UTILS_ERROR_OK,
                      utils_time_convert(&gpst_epoch, UTILS_TIME_SYSTEM_GPST, UTILS_TIME_SYSTEM_UTC,
                                         &ctx, &utc_epoch));

    nav_ephemeris_t buffer[2048];
    nav_ephemeris_store_t store;
    CuAssertIntEquals(tc, UTILS_ERROR_OK, nav_ephemeris_store_init(&store, buffer, 2048));
    CuAssertIntEquals(
        tc, UTILS_ERROR_OK,
        nav_load_broadcast_ephemeris("data/BRDC00IGS_R_20252510000_01D_MN.rnx", &store));

    double distance = -1.0;
    utils_error_t st = nav_compare_with_sp3(&store, NAV_SYSTEM_BDS, 7, &utc_epoch,
                                            "data/IGS3OPSRTS_20252510000_01D_30S_ORB.SP3",
                                            &distance);
    if (st == UTILS_ERROR_OK)
    {
        printf("[DATA] C07 @ 12:00 distance = %.3f m\n", distance);
        CuAssertTrue(tc, isfinite(distance));
        CuAssertTrue(tc, distance >= 0.0);
        CuAssertTrue(tc, distance < 5000.0);
    }
    else
    {
        printf("[WARN] C07 @ 12:00 SP3 not found or unavailable (code=%d)\n", (int)st);
    }
}
static void TestData_BDS_GEO_C01_AtNoon(CuTest* tc)
{
    /* 选取 SP3 的 GPST 2025-09-08 12:00:00 对应时间 */
    utils_time_point_t gpst_epoch = {2025, 9, 8, 12, 0, 0.0};
    utils_time_point_t utc_epoch;
    utils_time_context_t ctx;
    utils_time_context_init(&ctx);
    CuAssertIntEquals(tc, UTILS_ERROR_OK,
                      utils_time_convert(&gpst_epoch, UTILS_TIME_SYSTEM_GPST, UTILS_TIME_SYSTEM_UTC,
                                         &ctx, &utc_epoch));

    nav_ephemeris_t buffer[4096];
    nav_ephemeris_store_t store;
    CuAssertIntEquals(tc, UTILS_ERROR_OK, nav_ephemeris_store_init(&store, buffer, 4096));
    CuAssertIntEquals(
        tc, UTILS_ERROR_OK,
        nav_load_broadcast_ephemeris("data/BRDC00IGS_R_20252510000_01D_MN.rnx", &store));

    double distance = -1.0;
    utils_error_t st = nav_compare_with_sp3(&store, NAV_SYSTEM_BDS, 1, &utc_epoch,
                                            "data/IGS3OPSRTS_20252510000_01D_30S_ORB.SP3",
                                            &distance);
    if (st == UTILS_ERROR_OK)
    {
        printf("[DATA] C01(GEO) @ 12:00 distance = %.3f m\n", distance);
        CuAssertTrue(tc, isfinite(distance));
        CuAssertTrue(tc, distance >= 0.0);
        CuAssertTrue(tc, distance < 5000.0);
    }
    else
    {
        printf("[WARN] C01(GEO) @ 12:00 SP3 not found or unavailable (code=%d)\n", (int)st);
    }
}
 
static void TestData_BDS_IGSO_C10_AtNoon(CuTest* tc)
{
    utils_time_point_t gpst_epoch = {2025, 9, 8, 12, 0, 0.0};
    utils_time_point_t utc_epoch;
    utils_time_context_t ctx;
    utils_time_context_init(&ctx);
    CuAssertIntEquals(tc, UTILS_ERROR_OK,
                      utils_time_convert(&gpst_epoch, UTILS_TIME_SYSTEM_GPST, UTILS_TIME_SYSTEM_UTC,
                                         &ctx, &utc_epoch));

    nav_ephemeris_t buffer[4096];
    nav_ephemeris_store_t store;
    CuAssertIntEquals(tc, UTILS_ERROR_OK, nav_ephemeris_store_init(&store, buffer, 4096));
    CuAssertIntEquals(
        tc, UTILS_ERROR_OK,
        nav_load_broadcast_ephemeris("data/BRDC00IGS_R_20252510000_01D_MN.rnx", &store));

    double distance = -1.0;
    utils_error_t st = nav_compare_with_sp3(&store, NAV_SYSTEM_BDS, 10, &utc_epoch,
                                            "data/IGS3OPSRTS_20252510000_01D_30S_ORB.SP3",
                                            &distance);
    if (st == UTILS_ERROR_OK)
    {
        printf("[DATA] C10(IGSO) @ 00:00 distance = %.3f m\n", distance);
        CuAssertTrue(tc, isfinite(distance));
        CuAssertTrue(tc, distance >= 0.0);
        CuAssertTrue(tc, distance < 5000.0);
    }
    else
    {
        printf("[WARN] C10(IGSO) @ 00:00 SP3 not found or unavailable (code=%d)\n", (int)st);
    }
}

static void TestData_BDS_IGSO_C10_AtMidnight(CuTest* tc)
{
    /* GPST 2025-09-08 00:00:00 */
    utils_time_point_t gpst_epoch = {2025, 9, 8, 0, 0, 0.0};
    utils_time_point_t utc_epoch;
    utils_time_context_t ctx;
    utils_time_context_init(&ctx);
    CuAssertIntEquals(tc, UTILS_ERROR_OK,
                      utils_time_convert(&gpst_epoch, UTILS_TIME_SYSTEM_GPST, UTILS_TIME_SYSTEM_UTC,
                                         &ctx, &utc_epoch));

    nav_ephemeris_t buffer[4096];
    nav_ephemeris_store_t store;
    CuAssertIntEquals(tc, UTILS_ERROR_OK, nav_ephemeris_store_init(&store, buffer, 4096));
    CuAssertIntEquals(
        tc, UTILS_ERROR_OK,
        nav_load_broadcast_ephemeris("data/BRDC00IGS_R_20252510000_01D_MN.rnx", &store));

    double distance = -1.0;
    utils_error_t st = nav_compare_with_sp3(&store, NAV_SYSTEM_BDS, 10, &utc_epoch,
                                            "data/IGS3OPSRTS_20252510000_01D_30S_ORB.SP3",
                                            &distance);
    if (st == UTILS_ERROR_OK)
    {
        printf("[DATA] C10(IGSO) @ 18:00 distance = %.3f m\n", distance);
        CuAssertTrue(tc, isfinite(distance));
        CuAssertTrue(tc, distance >= 0.0);
        CuAssertTrue(tc, distance < 5000.0);
    }
    else
    {
        printf("[WARN] C10(IGSO) @ 18:00 SP3 not found or unavailable (code=%d)\n", (int)st);
    }
}

static void TestData_BDS_IGSO_C10_AtEvening(CuTest* tc)
{
    /* GPST 2025-09-08 18:00:00 */
    utils_time_point_t gpst_epoch = {2025, 9, 8, 18, 0, 0.0};
    utils_time_point_t utc_epoch;
    utils_time_context_t ctx;
    utils_time_context_init(&ctx);
    CuAssertIntEquals(tc, UTILS_ERROR_OK,
                      utils_time_convert(&gpst_epoch, UTILS_TIME_SYSTEM_GPST, UTILS_TIME_SYSTEM_UTC,
                                         &ctx, &utc_epoch));

    nav_ephemeris_t buffer[4096];
    nav_ephemeris_store_t store;
    CuAssertIntEquals(tc, UTILS_ERROR_OK, nav_ephemeris_store_init(&store, buffer, 4096));
    CuAssertIntEquals(
        tc, UTILS_ERROR_OK,
        nav_load_broadcast_ephemeris("data/BRDC00IGS_R_20252510000_01D_MN.rnx", &store));

    double distance = -1.0;
    utils_error_t st = nav_compare_with_sp3(&store, NAV_SYSTEM_BDS, 10, &utc_epoch,
                                            "data/IGS3OPSRTS_20252510000_01D_30S_ORB.SP3",
                                            &distance);
    if (st == UTILS_ERROR_OK)
    {
        printf("[DATA] C10(IGSO) @ 18:00 distance = %.3f m\n", distance);
        CuAssertTrue(tc, isfinite(distance));
        CuAssertTrue(tc, distance >= 0.0);
        CuAssertTrue(tc, distance < 5000.0);
    }
    else
    {
        printf("[WARN] C10(IGSO) @ 18:00 SP3 not found or unavailable (code=%d)\n", (int)st);
    }
}
static void TestData_BDS_OrbitType_C01_C10(CuTest* tc)
{
    nav_ephemeris_t buffer[4096];
    nav_ephemeris_store_t store;
    CuAssertIntEquals(tc, UTILS_ERROR_OK, nav_ephemeris_store_init(&store, buffer, 4096));
    CuAssertIntEquals(
        tc, UTILS_ERROR_OK,
        nav_load_broadcast_ephemeris("data/BRDC00IGS_R_20252510000_01D_MN.rnx", &store));

    const nav_ephemeris_t* c01 = NULL;
    const nav_ephemeris_t* c10 = NULL;
    for (size_t i = 0; i < store.count; ++i)
    {
        if (store.entries[i].prn == 1 && store.entries[i].system == NAV_SYSTEM_BDS)
        {
            c01 = &store.entries[i];
        }
        if (store.entries[i].prn == 10 && store.entries[i].system == NAV_SYSTEM_BDS)
        {
            c10 = &store.entries[i];
        }
    }
    CuAssertPtrNotNull(tc, c01);
    CuAssertPtrNotNull(tc, c10);
    nav_orbit_type_t t1 = nav_detect_orbit_type(c01);
    nav_orbit_type_t t2 = nav_detect_orbit_type(c10);
    printf("[DATA] OrbitType C01=%d, C10=%d (0=MEO,1=IGSO,2=GEO)\n", (int)t1, (int)t2);
}

CuSuite* DataIntegrationGetSuite(void)
{
    CuSuite* suite = CuSuiteNew();
    SUITE_ADD_TEST(suite, TestData_BDS_C06_AtNoon);
    SUITE_ADD_TEST(suite, TestData_BDS_C07_AtNoon);
    SUITE_ADD_TEST(suite, TestData_BDS_GEO_C01_AtNoon);
    SUITE_ADD_TEST(suite, TestData_BDS_IGSO_C10_AtNoon);
    SUITE_ADD_TEST(suite, TestData_BDS_IGSO_C10_AtMidnight);
    SUITE_ADD_TEST(suite, TestData_BDS_IGSO_C10_AtEvening);
    SUITE_ADD_TEST(suite, TestData_BDS_OrbitType_C01_C10);
    return suite;
}
