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

static void TestNav_InitSuccess(CuTest* tc)
{
    nav_ephemeris_store_t store;
    nav_ephemeris_t buffer[4];
    CuAssertIntEquals(tc, UTILS_ERROR_OK, nav_ephemeris_store_init(&store, buffer, 4));
    CuAssertPtrEquals(tc, buffer, store.entries);
    CuAssertIntEquals(tc, 4, (int)store.capacity);
    CuAssertIntEquals(tc, 0, (int)store.count);
}

static void TestNav_LoadValidation(CuTest* tc)
{
    nav_ephemeris_store_t store;
    nav_ephemeris_t buffer[1];
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, nav_load_broadcast_ephemeris(NULL, &store));
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT,
                      nav_load_broadcast_ephemeris("test.rnx", NULL));
    CuAssertIntEquals(tc, UTILS_ERROR_OK, nav_ephemeris_store_init(&store, buffer, 1));
    store.entries = NULL;
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT,
                      nav_load_broadcast_ephemeris("test.rnx", &store));
    store.entries = buffer;
    store.capacity = 0;
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT,
                      nav_load_broadcast_ephemeris("test.rnx", &store));
}

static void TestNav_LoadNotFound(CuTest* tc)
{
    nav_ephemeris_store_t store;
    nav_ephemeris_t buffer[2];
    CuAssertIntEquals(tc, UTILS_ERROR_OK, nav_ephemeris_store_init(&store, buffer, 2));
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, nav_load_broadcast_ephemeris("", &store));
    CuAssertIntEquals(tc, UTILS_ERROR_NOT_FOUND,
                      nav_load_broadcast_ephemeris("missing.rnx", &store));
    CuAssertIntEquals(tc, 0, (int)store.count);
}

/**
 * @brief 导航模块测试套件。
 * @return 新创建的 CuSuite 指针。
 */
CuSuite* NavGetSuite(void)
{
    CuSuite* suite = CuSuiteNew();
    SUITE_ADD_TEST(suite, TestNav_InitInvalidArgs);
    SUITE_ADD_TEST(suite, TestNav_InitSuccess);
    SUITE_ADD_TEST(suite, TestNav_LoadValidation);
    SUITE_ADD_TEST(suite, TestNav_LoadNotFound);
    return suite;
}
