#include <math.h>

#include "CuTest.h"
#include "track.h"

static void TestTrack_InitInvalidArgs(CuTest* tc)
{
    track_sequence_t sequence;
    track_point_t buffer[2];
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, track_sequence_init(NULL, buffer, 2));
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, track_sequence_init(&sequence, NULL, 2));
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, track_sequence_init(&sequence, buffer, 0));
}

static void TestTrack_LoadFromCsv(CuTest* tc)
{
    track_sequence_t sequence;
    track_point_t buffer[3];
    CuAssertIntEquals(tc, UTILS_ERROR_OK, track_sequence_init(&sequence, buffer, 3));
    CuAssertIntEquals(tc, UTILS_ERROR_OK,
                      track_sequence_load_csv("tests/fixtures/sample_track.csv", &sequence));
    CuAssertIntEquals(tc, 2, (int)sequence.count);

    CuAssertDblEquals(tc, 0.0, sequence.points[0].timestamp.second, 1e-12);
    CuAssertDblEquals(tc, 34.500000, sequence.points[0].latitude_deg, 1e-6);
    CuAssertDblEquals(tc, 113.200000, sequence.points[0].longitude_deg, 1e-6);
    CuAssertDblEquals(tc, 1500.0, sequence.points[0].height_m, 1e-6);

    CuAssertDblEquals(tc, 1.0, sequence.points[1].timestamp.second, 1e-12);
    CuAssertDblEquals(tc, 34.500100, sequence.points[1].latitude_deg, 1e-6);
    CuAssertDblEquals(tc, -5.0, sequence.points[1].velocity_east_mps, 1e-6);
    CuAssertDblEquals(tc, 1.0, sequence.points[1].velocity_up_mps, 1e-6);
}

static void TestTrack_LoadCapacityOverflow(CuTest* tc)
{
    track_sequence_t sequence;
    track_point_t buffer[1];
    CuAssertIntEquals(tc, UTILS_ERROR_OK, track_sequence_init(&sequence, buffer, 1));
    CuAssertIntEquals(tc, UTILS_ERROR_OUT_OF_RANGE,
                      track_sequence_load_csv("tests/fixtures/sample_track.csv", &sequence));
    CuAssertIntEquals(tc, 1, (int)sequence.count);
}

static void TestTrack_LoadFormatError(CuTest* tc)
{
    track_sequence_t sequence;
    track_point_t buffer[2];
    CuAssertIntEquals(tc, UTILS_ERROR_OK, track_sequence_init(&sequence, buffer, 2));
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT,
                      track_sequence_load_csv("tests/fixtures/bad_track.csv", &sequence));
}

static void TestTrack_LoadNotFound(CuTest* tc)
{
    track_sequence_t sequence;
    track_point_t buffer[1];
    CuAssertIntEquals(tc, UTILS_ERROR_OK, track_sequence_init(&sequence, buffer, 1));
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, track_sequence_load_csv("", &sequence));
    CuAssertIntEquals(tc, UTILS_ERROR_NOT_FOUND, track_sequence_load_csv("missing.csv", &sequence));
}

/**
 * @brief 轨迹模块测试套件。
 * @return 新创建的 CuSuite 指针。
 */
CuSuite* TrackGetSuite(void)
{
    CuSuite* suite = CuSuiteNew();
    SUITE_ADD_TEST(suite, TestTrack_InitInvalidArgs);
    SUITE_ADD_TEST(suite, TestTrack_LoadFromCsv);
    SUITE_ADD_TEST(suite, TestTrack_LoadCapacityOverflow);
    SUITE_ADD_TEST(suite, TestTrack_LoadFormatError);
    SUITE_ADD_TEST(suite, TestTrack_LoadNotFound);
    return suite;
}
