#include "CuTest.h"
#include "sp3.h"
#include "utils_time.h"

static void TestSp3_FindPositionGps(CuTest* tc)
{
    utils_time_point_t epoch = {2023, 1, 1, 0, 0, 10.0};
    double position[3];
    CuAssertIntEquals(
        tc, UTILS_ERROR_OK,
        sp3_find_position("tests/fixtures/sample_sp3.sp3", NAV_SYSTEM_GPS, 1, &epoch, position));
    CuAssertDblEquals(tc, 25992741.73087686, position[0], 1e-3);
    CuAssertDblEquals(tc, -5156924.068841961, position[1], 1e-3);
    CuAssertDblEquals(tc, 75407.38626902776, position[2], 1e-3);
}

static void TestSp3_FindPositionBds(CuTest* tc)
{
    utils_time_point_t epoch = {2023, 1, 1, 0, 0, 10.0};
    double position[3];
    CuAssertIntEquals(
        tc, UTILS_ERROR_OK,
        sp3_find_position("tests/fixtures/sample_sp3.sp3", NAV_SYSTEM_BDS, 2, &epoch, position));
    CuAssertDblEquals(tc, 12866653.248549717, position[0], 1e-3);
    CuAssertDblEquals(tc, -23903097.474027783, position[1], 1e-3);
    CuAssertDblEquals(tc, -8068653.026293997, position[2], 1e-3);
}

CuSuite* Sp3GetSuite(void)
{
    CuSuite* suite = CuSuiteNew();
    SUITE_ADD_TEST(suite, TestSp3_FindPositionGps);
    SUITE_ADD_TEST(suite, TestSp3_FindPositionBds);
    return suite;
}
