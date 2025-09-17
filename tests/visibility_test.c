#include "CuTest.h"
#include "utils_math.h"
#include "visibility.h"
#include <string.h>

static void TestVisibility_InvalidArgs(CuTest* tc)
{
    visibility_input_t input;
    visibility_output_t output;

    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, visibility_eval(NULL, &output));
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, visibility_eval(&input, NULL));

    input.track = NULL;
    input.track_count = 0;
    input.satellites = NULL;
    input.satellite_count = 0;
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, visibility_eval(&input, &output));
}

static void TestVisibility_NotImplemented(CuTest* tc)
{
    track_point_t track[1];
    memset(track, 0, sizeof(track));
    track[0].latitude_deg = 0.0;
    track[0].longitude_deg = 0.0;
    track[0].height_m = 0.0;
    nav_satellite_state_t sats[2];
    memset(sats, 0, sizeof(sats));
    sats[0].prn = 1;
    sats[1].prn = 2;

    sats[0].position_ecef[0] = 6378137.0 + 1000.0;
    sats[1].position_ecef[0] = 6378137.0 - 10.0;
    visibility_result_t results[2];

    visibility_input_t input;
    input.track = track;
    input.track_count = 1;
    input.satellites = sats;
    input.satellite_count = 2;
    input.reference_lla.latitude_rad = 0.0;
    input.reference_lla.longitude_rad = 0.0;
    input.reference_lla.height_m = 0.0;

    visibility_output_t output;
    output.results = results;
    output.capacity = 2;
    output.count = 0;

    CuAssertIntEquals(tc, UTILS_ERROR_NOT_IMPLEMENTED, visibility_eval(&input, &output));
    CuAssertIntEquals(tc, 2, (int)output.count);
    CuAssertIntEquals(tc, 1, results[0].is_visible);
    CuAssertIntEquals(tc, 0, results[1].is_visible);
}

static void TestVisibility_OutOfRange(CuTest* tc)
{
    track_point_t track[1];
    memset(track, 0, sizeof(track));
    track[0].latitude_deg = 0.0;
    track[0].longitude_deg = 0.0;
    track[0].height_m = 0.0;
    nav_satellite_state_t sats[2];
    memset(sats, 0, sizeof(sats));
    visibility_result_t results[1];

    visibility_input_t input;
    input.track = track;
    input.track_count = 1;
    input.satellites = sats;
    input.satellite_count = 2;
    input.reference_lla.latitude_rad = 0.0;
    input.reference_lla.longitude_rad = 0.0;
    input.reference_lla.height_m = 0.0;

    visibility_output_t output;
    output.results = results;
    output.capacity = 1;

    CuAssertIntEquals(tc, UTILS_ERROR_OUT_OF_RANGE, visibility_eval(&input, &output));
}

CuSuite* VisibilityGetSuite(void)
{
    CuSuite* suite = CuSuiteNew();
    SUITE_ADD_TEST(suite, TestVisibility_InvalidArgs);
    SUITE_ADD_TEST(suite, TestVisibility_NotImplemented);
    SUITE_ADD_TEST(suite, TestVisibility_OutOfRange);
    return suite;
}
