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

    CuAssertIntEquals(tc, 1, store.entries[0].prn);
    CuAssertDblEquals(tc, 4.320000000e+05, store.entries[0].toe_seconds, 1e-6);
    CuAssertDblEquals(tc, 5.153795959e+03, store.entries[0].sqrt_a, 1e-6);
    CuAssertDblEquals(tc, 2.345678901e-03, store.entries[0].eccentricity, 1e-12);
    CuAssertDblEquals(tc, 9.876543210e-01, store.entries[0].inclination, 1e-12);

    CuAssertIntEquals(tc, 2, store.entries[1].prn);
    CuAssertDblEquals(tc, 3.600000000e+05, store.entries[1].toe_seconds, 1e-6);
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

static void TestNav_PropagateNotImplemented(CuTest* tc)
{
    nav_ephemeris_store_t store;
    nav_ephemeris_t buffer[4];
    nav_satellite_state_t state;
    utils_time_point_t epoch = {2023, 1, 1, 0, 0, 10.0};

    CuAssertIntEquals(tc, UTILS_ERROR_OK, nav_ephemeris_store_init(&store, buffer, 4));
    CuAssertIntEquals(tc, UTILS_ERROR_OK,
                      nav_load_broadcast_ephemeris("tests/fixtures/sample_nav.rnx", &store));

    CuAssertIntEquals(tc, UTILS_ERROR_NOT_IMPLEMENTED,
                      nav_propagate_satellite(&store, 1, &epoch, &state));
    CuAssertIntEquals(tc, 1, state.prn);
    CuAssertIntEquals(tc, epoch.year, state.epoch.year);
    CuAssertDblEquals(tc, 10.0, state.epoch.second, 1e-12);
    CuAssertDblEquals(tc, 0.0, state.position_ecef[0], 1e-12);
    CuAssertDblEquals(tc, 0.0, state.velocity_ecef[2], 1e-12);
}

static void TestNav_PropagateErrors(CuTest* tc)
{
    nav_ephemeris_store_t store;
    nav_ephemeris_t buffer[2];
    nav_satellite_state_t state;
    utils_time_point_t epoch = {2023, 1, 1, 0, 0, 0.0};

    CuAssertIntEquals(tc, UTILS_ERROR_OK, nav_ephemeris_store_init(&store, buffer, 2));
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT,
                      nav_propagate_satellite(&store, 1, NULL, &state));
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT,
                      nav_propagate_satellite(&store, 1, &epoch, NULL));
    CuAssertIntEquals(tc, UTILS_ERROR_NOT_FOUND,
                      nav_propagate_satellite(&store, 1, &epoch, &state));

    CuAssertIntEquals(tc, UTILS_ERROR_OK,
                      nav_load_broadcast_ephemeris("tests/fixtures/sample_nav.rnx", &store));
    CuAssertIntEquals(tc, UTILS_ERROR_NOT_FOUND,
                      nav_propagate_satellite(&store, 99, &epoch, &state));
}

/**
 * @brief 导航模块测试套件。
 * @return 新创建的 CuSuite 指针。
 */
CuSuite* NavGetSuite(void)
{
    CuSuite* suite = CuSuiteNew();
    SUITE_ADD_TEST(suite, TestNav_InitInvalidArgs);
    SUITE_ADD_TEST(suite, TestNav_LoadFromFile);
    SUITE_ADD_TEST(suite, TestNav_LoadCapacityOverflow);
    SUITE_ADD_TEST(suite, TestNav_LoadFormatError);
    SUITE_ADD_TEST(suite, TestNav_LoadNotFound);
    SUITE_ADD_TEST(suite, TestNav_PropagateNotImplemented);
    SUITE_ADD_TEST(suite, TestNav_PropagateErrors);
    return suite;
}
