#include "CuTest.h"
#include "utils_math.h"
#include "visibility.h"
#include <string.h>

static void TestVisibility_InvalidArgs(CuTest* tc)
{
    visibility_input_t input;
    visibility_output_t output;
    memset(&input, 0, sizeof(input));
    memset(&output, 0, sizeof(output));

    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, visibility_eval(NULL, &output));
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, visibility_eval(&input, NULL));

    input.track = NULL;
    input.track_count = 0;
    input.satellites = NULL;
    input.satellite_count = 0;

    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, visibility_eval(&input, &output));

    track_point_t track[1];
    nav_satellite_state_t sats[1];
    visibility_result_t results[1];
    memset(track, 0, sizeof(track));
    memset(sats, 0, sizeof(sats));

    input.track = track;
    input.track_count = 1;
    input.satellites = sats;
    input.satellite_count = 1;
    input.reference_lla.latitude_rad = 0.0;
    input.reference_lla.longitude_rad = 0.0;
    input.reference_lla.height_m = 0.0;
    input.elevation_threshold_deg = -1.0;

    output.results = results;
    output.capacity = 1;

    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, visibility_eval(&input, &output));
}

static void TestVisibility_Success(CuTest* tc)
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
    memset(&input, 0, sizeof(input));
    input.track = track;
    input.track_count = 1;
    input.satellites = sats;
    input.satellite_count = 2;
    input.reference_lla.latitude_rad = 0.0;
    input.reference_lla.longitude_rad = 0.0;
    input.reference_lla.height_m = 0.0;
    input.elevation_threshold_deg = 5.0;

    visibility_output_t output;
    memset(&output, 0, sizeof(output));
    output.results = results;
    output.capacity = 2;

    CuAssertIntEquals(tc, UTILS_ERROR_OK, visibility_eval(&input, &output));
    CuAssertIntEquals(tc, 2, (int)output.count);
    CuAssertIntEquals(tc, 1, results[0].is_visible);
    CuAssertIntEquals(tc, 0, results[1].is_visible);
}

static void TestVisibility_DefaultThreshold(CuTest* tc)
{
    track_point_t track[1];
    memset(track, 0, sizeof(track));
    nav_satellite_state_t sats[1];
    memset(sats, 0, sizeof(sats));
    sats[0].prn = 3;
    sats[0].position_ecef[0] = 6378137.0 + 500.0;
    visibility_result_t results[1];

    visibility_input_t input;
    memset(&input, 0, sizeof(input));
    input.track = track;
    input.track_count = 1;
    input.satellites = sats;
    input.satellite_count = 1;
    input.reference_lla.latitude_rad = 0.0;
    input.reference_lla.longitude_rad = 0.0;
    input.reference_lla.height_m = 0.0;
    input.elevation_threshold_deg = 0.0;

    visibility_output_t output;
    memset(&output, 0, sizeof(output));
    output.results = results;
    output.capacity = 1;

    CuAssertIntEquals(tc, UTILS_ERROR_OK, visibility_eval(&input, &output));
    CuAssertIntEquals(tc, 1, (int)output.count);
    CuAssertIntEquals(tc, 1, results[0].is_visible);
}

static void TestVisibility_CustomThreshold(CuTest* tc)
{
    track_point_t track[1];
    memset(track, 0, sizeof(track));
    track[0].latitude_deg = 0.0;
    track[0].longitude_deg = 0.0;
    track[0].height_m = 0.0;
    nav_satellite_state_t sats[1];
    memset(sats, 0, sizeof(sats));
    sats[0].prn = 4;
    sats[0].position_ecef[0] = 6378137.0 + 1000.0;
    sats[0].position_ecef[1] = 30000.0;
    sats[0].position_ecef[2] = 0.0;
    visibility_result_t results[1];

    visibility_input_t input;
    memset(&input, 0, sizeof(input));
    input.track = track;
    input.track_count = 1;
    input.satellites = sats;
    input.satellite_count = 1;
    input.reference_lla.latitude_rad = 0.0;
    input.reference_lla.longitude_rad = 0.0;
    input.reference_lla.height_m = 0.0;

    visibility_output_t output;
    memset(&output, 0, sizeof(output));
    output.results = results;
    output.capacity = 1;

    input.elevation_threshold_deg = 1.0;
    CuAssertIntEquals(tc, UTILS_ERROR_OK, visibility_eval(&input, &output));
    CuAssertIntEquals(tc, 1, (int)output.count);
    CuAssertIntEquals(tc, 1, results[0].is_visible);

    memset(results, 0, sizeof(results));
    output.count = 0;
    input.elevation_threshold_deg = 5.0;
    CuAssertIntEquals(tc, UTILS_ERROR_OK, visibility_eval(&input, &output));
    CuAssertIntEquals(tc, 1, (int)output.count);
    CuAssertIntEquals(tc, 0, results[0].is_visible);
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
    memset(&input, 0, sizeof(input));
    input.track = track;
    input.track_count = 1;
    input.satellites = sats;
    input.satellite_count = 2;
    input.reference_lla.latitude_rad = 0.0;
    input.reference_lla.longitude_rad = 0.0;
    input.reference_lla.height_m = 0.0;
    input.elevation_threshold_deg = 5.0;

    visibility_output_t output;
    memset(&output, 0, sizeof(output));
    output.results = results;
    output.capacity = 1;

    CuAssertIntEquals(tc, UTILS_ERROR_OUT_OF_RANGE, visibility_eval(&input, &output));
}

CuSuite* VisibilityGetSuite(void)
{
    CuSuite* suite = CuSuiteNew();
    SUITE_ADD_TEST(suite, TestVisibility_InvalidArgs);
    SUITE_ADD_TEST(suite, TestVisibility_Success);
    SUITE_ADD_TEST(suite, TestVisibility_DefaultThreshold);
    SUITE_ADD_TEST(suite, TestVisibility_CustomThreshold);
    SUITE_ADD_TEST(suite, TestVisibility_OutOfRange);
    return suite;
}
