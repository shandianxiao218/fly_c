#include <math.h>

#include "CuTest.h"
#include "utils_time.h"

static utils_time_point_t utils_time_make_point(int year, int month, int day, int hour, int minute,
                                                double second)
{
    utils_time_point_t point;
    point.year = year;
    point.month = month;
    point.day = day;
    point.hour = hour;
    point.minute = minute;
    point.second = second;
    return point;
}

static void TestTime_UtcToGpstBasic(CuTest* tc)
{
    utils_time_point_t utc = utils_time_make_point(2023, 1, 1, 0, 0, 0.0);
    utils_time_point_t gpst;
    CuAssertIntEquals(
        tc, UTILS_ERROR_OK,
        utils_time_convert(&utc, UTILS_TIME_SYSTEM_UTC, UTILS_TIME_SYSTEM_GPST, NULL, &gpst));
    CuAssertIntEquals(tc, 2023, gpst.year);
    CuAssertIntEquals(tc, 1, gpst.month);
    CuAssertIntEquals(tc, 1, gpst.day);
    CuAssertIntEquals(tc, UTILS_ERROR_OK, gpst.hour);
    CuAssertIntEquals(tc, UTILS_ERROR_OK, gpst.minute);
    CuAssertDblEquals(tc, 18.0, gpst.second, 1e-9);
}

static void TestTime_GpstToUtcRoundtrip(CuTest* tc)
{
    utils_time_point_t gpst = utils_time_make_point(2023, 1, 1, 0, 0, 18.0);
    utils_time_point_t utc;
    CuAssertIntEquals(
        tc, UTILS_ERROR_OK,
        utils_time_convert(&gpst, UTILS_TIME_SYSTEM_GPST, UTILS_TIME_SYSTEM_UTC, NULL, &utc));
    CuAssertIntEquals(tc, 2023, utc.year);
    CuAssertIntEquals(tc, 1, utc.month);
    CuAssertIntEquals(tc, 1, utc.day);
    CuAssertIntEquals(tc, UTILS_ERROR_OK, utc.hour);
    CuAssertIntEquals(tc, UTILS_ERROR_OK, utc.minute);
    CuAssertDblEquals(tc, 0.0, utc.second, 1e-9);
}

static void TestTime_UtcToBdt(CuTest* tc)
{
    utils_time_point_t utc = utils_time_make_point(2023, 1, 1, 0, 0, 0.0);
    utils_time_point_t bdt;
    CuAssertIntEquals(
        tc, UTILS_ERROR_OK,
        utils_time_convert(&utc, UTILS_TIME_SYSTEM_UTC, UTILS_TIME_SYSTEM_BDT, NULL, &bdt));
    CuAssertIntEquals(tc, 2023, bdt.year);
    CuAssertIntEquals(tc, 1, bdt.month);
    CuAssertIntEquals(tc, 1, bdt.day);
    CuAssertIntEquals(tc, UTILS_ERROR_OK, bdt.hour);
    CuAssertIntEquals(tc, UTILS_ERROR_OK, bdt.minute);
    CuAssertDblEquals(tc, 4.0, bdt.second, 1e-9);
}

static void TestTime_BdtToUtc(CuTest* tc)
{
    utils_time_point_t bdt = utils_time_make_point(2023, 1, 1, 0, 0, 4.0);
    utils_time_point_t utc;
    CuAssertIntEquals(
        tc, UTILS_ERROR_OK,
        utils_time_convert(&bdt, UTILS_TIME_SYSTEM_BDT, UTILS_TIME_SYSTEM_UTC, NULL, &utc));
    CuAssertIntEquals(tc, 2023, utc.year);
    CuAssertIntEquals(tc, 1, utc.month);
    CuAssertIntEquals(tc, 1, utc.day);
    CuAssertIntEquals(tc, UTILS_ERROR_OK, utc.hour);
    CuAssertIntEquals(tc, UTILS_ERROR_OK, utc.minute);
    CuAssertDblEquals(tc, 0.0, utc.second, 1e-9);
}

static void TestTime_LeapSecondForward(CuTest* tc)
{
    utils_time_point_t utc = utils_time_make_point(2016, 12, 31, 23, 59, 59.0);
    utils_time_point_t gpst;
    CuAssertIntEquals(
        tc, UTILS_ERROR_OK,
        utils_time_convert(&utc, UTILS_TIME_SYSTEM_UTC, UTILS_TIME_SYSTEM_GPST, NULL, &gpst));
    CuAssertIntEquals(tc, 2017, gpst.year);
    CuAssertIntEquals(tc, 1, gpst.month);
    CuAssertIntEquals(tc, 1, gpst.day);
    CuAssertIntEquals(tc, UTILS_ERROR_OK, gpst.hour);
    CuAssertIntEquals(tc, UTILS_ERROR_OK, gpst.minute);
    CuAssertDblEquals(tc, 16.0, gpst.second, 1e-9);
}

static void TestTime_LeapSecondReverse(CuTest* tc)
{
    utils_time_point_t gpst = utils_time_make_point(2017, 1, 1, 0, 0, 17.0);
    utils_time_point_t utc;
    CuAssertIntEquals(
        tc, UTILS_ERROR_OK,
        utils_time_convert(&gpst, UTILS_TIME_SYSTEM_GPST, UTILS_TIME_SYSTEM_UTC, NULL, &utc));
    CuAssertIntEquals(tc, 2016, utc.year);
    CuAssertIntEquals(tc, 12, utc.month);
    CuAssertIntEquals(tc, 31, utc.day);
    CuAssertIntEquals(tc, 23, utc.hour);
    CuAssertIntEquals(tc, 59, utc.minute);
    CuAssertDblEquals(tc, 60.0, utc.second, 1e-9);
}

static void TestTime_ContextOverride(CuTest* tc)
{
    utils_time_context_t ctx;
    utils_time_context_init(&ctx);
    ctx.override_leap_seconds = 20;

    utils_time_point_t utc = utils_time_make_point(2025, 1, 1, 0, 0, 0.0);
    utils_time_point_t gpst;
    CuAssertIntEquals(
        tc, UTILS_ERROR_OK,
        utils_time_convert(&utc, UTILS_TIME_SYSTEM_UTC, UTILS_TIME_SYSTEM_GPST, &ctx, &gpst));
    CuAssertDblEquals(tc, 20.0, gpst.second, 1e-9);
}

/**
 * @brief 构建时间模块的测试套件。
 * @return 返回新创建的 CuSuite 指针。
 */
CuSuite* UtilsTimeGetSuite(void)
{
    CuSuite* suite = CuSuiteNew();
    SUITE_ADD_TEST(suite, TestTime_UtcToGpstBasic);
    SUITE_ADD_TEST(suite, TestTime_GpstToUtcRoundtrip);
    SUITE_ADD_TEST(suite, TestTime_UtcToBdt);
    SUITE_ADD_TEST(suite, TestTime_BdtToUtc);
    SUITE_ADD_TEST(suite, TestTime_LeapSecondForward);
    SUITE_ADD_TEST(suite, TestTime_LeapSecondReverse);
    SUITE_ADD_TEST(suite, TestTime_ContextOverride);
    return suite;
}
