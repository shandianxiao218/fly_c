#include <math.h>

#include "CuTest.h"
#include "nav.h"

static void TestNav_InitInvalidArgs(CuTest* tc)
{
    nav_ephemeris_store_t store;
    nav_ephemeris_t buffer[2];
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, nav_ephemeris_store_init(NULL, buffer, 2));
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, nav_ephemeris_store_init(&store, NULL, 2));
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT,
                      nav_ephemeris_store_init(&store, buffer, 0));
}

static void TestNav_LoadFromFile(CuTest* tc)
{
    nav_ephemeris_store_t store;
    nav_ephemeris_t buffer[4];
    CuAssertIntEquals(tc, UTILS_ERROR_OK, nav_ephemeris_store_init(&store, buffer, 4));
    CuAssertIntEquals(tc, UTILS_ERROR_OK,
                      nav_load_broadcast_ephemeris("tests/fixtures/sample_nav.rnx", &store));
    CuAssertIntEquals(tc, 2, (int)store.count);

    const nav_ephemeris_t* gps = &store.entries[0];
    CuAssertIntEquals(tc, 1, gps->prn);
    CuAssertIntEquals(tc, NAV_SYSTEM_GPS, gps->system);
    CuAssertDblEquals(tc, 4.320000000e+05, gps->toe_seconds, 1e-6);
    CuAssertDblEquals(tc, 5.153795959e+03, gps->sqrt_a, 1e-6);
    CuAssertDblEquals(tc, 2.345678901e-03, gps->eccentricity, 1e-12);
    CuAssertDblEquals(tc, 2.345680000000e-07, gps->crs, 1e-18);
    CuAssertDblEquals(tc, 0.0, gps->delta_n, 1e-18);
    CuAssertDblEquals(tc, 9.876543210000e-01, gps->inclination, 1e-12);

    const nav_ephemeris_t* bds = &store.entries[1];
    CuAssertIntEquals(tc, 2, bds->prn);
    CuAssertIntEquals(tc, NAV_SYSTEM_BDS, bds->system);
    CuAssertDblEquals(tc, 3.600000000e+05, bds->toe_seconds, 1e-6);
    CuAssertDblEquals(tc, 5.323456789e+03, bds->sqrt_a, 1e-6);
    CuAssertDblEquals(tc, 1.234000000000e-03, bds->eccentricity, 1e-12);
    CuAssertDblEquals(tc, 1.111111111000e+00, bds->inclination, 1e-12);
}

static void TestNav_LoadCapacityOverflow(CuTest* tc)
{
    nav_ephemeris_store_t store;
    nav_ephemeris_t buffer[1];
    CuAssertIntEquals(tc, UTILS_ERROR_OK, nav_ephemeris_store_init(&store, buffer, 1));
    CuAssertIntEquals(tc, UTILS_ERROR_OUT_OF_RANGE,
                      nav_load_broadcast_ephemeris("tests/fixtures/sample_nav.rnx", &store));
}

static void TestNav_LoadFormatError(CuTest* tc)
{
    nav_ephemeris_store_t store;
    nav_ephemeris_t buffer[2];
    CuAssertIntEquals(tc, UTILS_ERROR_OK, nav_ephemeris_store_init(&store, buffer, 2));
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT,
                      nav_load_broadcast_ephemeris("tests/fixtures/bad_nav.rnx", &store));
}

static void TestNav_LoadNotFound(CuTest* tc)
{
    nav_ephemeris_store_t store;
    nav_ephemeris_t buffer[2];
    CuAssertIntEquals(tc, UTILS_ERROR_OK, nav_ephemeris_store_init(&store, buffer, 2));
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, nav_load_broadcast_ephemeris("", &store));
    CuAssertIntEquals(tc, UTILS_ERROR_NOT_FOUND,
                      nav_load_broadcast_ephemeris("tests/fixtures/missing.rnx", &store));
}

static void TestNav_PropagateErrors(CuTest* tc)
{
    nav_ephemeris_store_t store;
    nav_ephemeris_t buffer[2];
    nav_satellite_state_t state;
    utils_time_point_t epoch = {2023, 1, 1, 0, 0, 0.0};

    CuAssertIntEquals(tc, UTILS_ERROR_OK, nav_ephemeris_store_init(&store, buffer, 2));
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT,
                      nav_propagate_satellite(&store, NAV_SYSTEM_GPS, 1, NULL, &state));
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT,
                      nav_propagate_satellite(&store, NAV_SYSTEM_GPS, 1, &epoch, NULL));
    CuAssertIntEquals(tc, UTILS_ERROR_NOT_FOUND,
                      nav_propagate_satellite(&store, NAV_SYSTEM_GPS, 1, &epoch, &state));

    CuAssertIntEquals(tc, UTILS_ERROR_OK,
                      nav_load_broadcast_ephemeris("tests/fixtures/sample_nav.rnx", &store));
    CuAssertIntEquals(tc, UTILS_ERROR_NOT_FOUND,
                      nav_propagate_satellite(&store, NAV_SYSTEM_GPS, 99, &epoch, &state));
}

static void TestNav_PropagateGpsMatchesSp3(CuTest* tc)
{
    nav_ephemeris_store_t store;
    nav_ephemeris_t buffer[4];
    nav_satellite_state_t state;
    utils_time_point_t epoch = {2023, 1, 1, 0, 0, 10.0};

    CuAssertIntEquals(tc, UTILS_ERROR_OK, nav_ephemeris_store_init(&store, buffer, 4));
    CuAssertIntEquals(tc, UTILS_ERROR_OK,
                      nav_load_broadcast_ephemeris("tests/fixtures/sample_nav.rnx", &store));
    CuAssertIntEquals(tc, UTILS_ERROR_OK,
                      nav_propagate_satellite(&store, NAV_SYSTEM_GPS, 1, &epoch, &state));

    CuAssertDblEquals(tc, 26360920.44745519, state.position_ecef[0], 1e-3);
    CuAssertDblEquals(tc, -2165373.0963932914, state.position_ecef[1], 1e-3);
    CuAssertDblEquals(tc, 1623332.1687589580, state.position_ecef[2], 1e-3);
}

static void TestNav_PropagateBdsMatchesSp3(CuTest* tc)
{
    nav_ephemeris_store_t store;
    nav_ephemeris_t buffer[4];
    nav_satellite_state_t state;
    utils_time_point_t epoch = {2023, 1, 1, 0, 0, 10.0};

    CuAssertIntEquals(tc, UTILS_ERROR_OK, nav_ephemeris_store_init(&store, buffer, 4));
    CuAssertIntEquals(tc, UTILS_ERROR_OK,
                      nav_load_broadcast_ephemeris("tests/fixtures/sample_nav.rnx", &store));
    CuAssertIntEquals(tc, UTILS_ERROR_OK,
                      nav_propagate_satellite(&store, NAV_SYSTEM_BDS, 2, &epoch, &state));

    CuAssertDblEquals(tc, 16819964.944317247, state.position_ecef[0], 1e-3);
    CuAssertDblEquals(tc, 8491610.953094648, state.position_ecef[1], 1e-3);
    CuAssertDblEquals(tc, 21142216.511596736, state.position_ecef[2], 1e-3);
}

static void TestNav_CompareWithSp3(CuTest* tc)
{
    nav_ephemeris_store_t store;
    nav_ephemeris_t buffer[4];
    utils_time_point_t epoch = {2023, 1, 1, 0, 0, 10.0};
    double distance = 0.0;

    CuAssertIntEquals(tc, UTILS_ERROR_OK, nav_ephemeris_store_init(&store, buffer, 4));
    CuAssertIntEquals(tc, UTILS_ERROR_OK,
                      nav_load_broadcast_ephemeris("tests/fixtures/sample_nav.rnx", &store));

    CuAssertIntEquals(tc, UTILS_ERROR_OK,
                      nav_compare_with_sp3(&store, NAV_SYSTEM_GPS, 1, &epoch,
                                           "tests/fixtures/sample_sp3.sp3", &distance));
    CuAssertDblEquals(tc, 0.0, distance, 1e-3);

    CuAssertIntEquals(tc, UTILS_ERROR_OK,
                      nav_compare_with_sp3(&store, NAV_SYSTEM_BDS, 2, &epoch,
                                           "tests/fixtures/sample_sp3.sp3", &distance));
    CuAssertDblEquals(tc, 0.0, distance, 1e-3);
}

CuSuite* NavGetSuite(void)
{
    CuSuite* suite = CuSuiteNew();
    SUITE_ADD_TEST(suite, TestNav_InitInvalidArgs);
    SUITE_ADD_TEST(suite, TestNav_LoadFromFile);
    SUITE_ADD_TEST(suite, TestNav_LoadCapacityOverflow);
    SUITE_ADD_TEST(suite, TestNav_LoadFormatError);
    SUITE_ADD_TEST(suite, TestNav_LoadNotFound);
    SUITE_ADD_TEST(suite, TestNav_PropagateErrors);
    SUITE_ADD_TEST(suite, TestNav_PropagateGpsMatchesSp3);
    SUITE_ADD_TEST(suite, TestNav_PropagateBdsMatchesSp3);
    SUITE_ADD_TEST(suite, TestNav_CompareWithSp3);
    return suite;
}
