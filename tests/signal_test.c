#include <math.h>

#include "CuTest.h"
#include "signal.h"

static void TestSignal_InvalidArgs(CuTest* tc)
{
    signal_power_result_t result;
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, signal_estimate_power(NAN, 0.0, &result));
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, signal_estimate_power(45.0, NAN, &result));
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, signal_estimate_power(45.0, 0.0, NULL));
}

static void TestSignal_EstimateAndClassify(CuTest* tc)
{
    signal_power_result_t result;
    CuAssertIntEquals(tc, UTILS_ERROR_OK, signal_estimate_power(45.0, 0.0, &result));
    CuAssertDblEquals(tc, -130.0, result.rx_power_dbm, 1e-6);
    CuAssertIntEquals(tc, SIGNAL_QUALITY_FAIR, result.quality);

    CuAssertIntEquals(tc, UTILS_ERROR_OK, signal_estimate_power(55.0, 2.0, &result));
    CuAssertDblEquals(tc, -129.5, result.rx_power_dbm, 1e-6);
    CuAssertIntEquals(tc, SIGNAL_QUALITY_FAIR, result.quality);

    CuAssertIntEquals(tc, UTILS_ERROR_OK, signal_estimate_power(60.0, -5.0, &result));
    CuAssertDblEquals(tc, -121.25, result.rx_power_dbm, 1e-6);
    CuAssertIntEquals(tc, SIGNAL_QUALITY_GOOD, result.quality);
}

CuSuite* SignalGetSuite(void)
{
    CuSuite* suite = CuSuiteNew();
    SUITE_ADD_TEST(suite, TestSignal_InvalidArgs);
    SUITE_ADD_TEST(suite, TestSignal_EstimateAndClassify);
    return suite;
}
