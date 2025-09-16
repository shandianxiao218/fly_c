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

static void TestTrack_InitSuccess(CuTest* tc)
{
    track_sequence_t sequence;
    track_point_t buffer[3];
    CuAssertIntEquals(tc, UTILS_ERROR_OK, track_sequence_init(&sequence, buffer, 3));
    CuAssertPtrEquals(tc, buffer, sequence.points);
    CuAssertIntEquals(tc, 3, (int)sequence.capacity);
    CuAssertIntEquals(tc, 0, (int)sequence.count);
}

static void TestTrack_LoadValidation(CuTest* tc)
{
    track_sequence_t sequence;
    track_point_t buffer[1];
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, track_sequence_load_csv(NULL, &sequence));
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, track_sequence_load_csv("demo.csv", NULL));
    CuAssertIntEquals(tc, UTILS_ERROR_OK, track_sequence_init(&sequence, buffer, 1));
    sequence.points = NULL;
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT,
                      track_sequence_load_csv("demo.csv", &sequence));
    sequence.points = buffer;
    sequence.capacity = 0;
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT,
                      track_sequence_load_csv("demo.csv", &sequence));
}

static void TestTrack_LoadNotFound(CuTest* tc)
{
    track_sequence_t sequence;
    track_point_t buffer[1];
    CuAssertIntEquals(tc, UTILS_ERROR_OK, track_sequence_init(&sequence, buffer, 1));
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, track_sequence_load_csv("", &sequence));
    CuAssertIntEquals(tc, UTILS_ERROR_NOT_FOUND, track_sequence_load_csv("missing.csv", &sequence));
    CuAssertIntEquals(tc, 0, (int)sequence.count);
}

/**
 * @brief 轨迹模块测试套件。
 * @return 新创建的 CuSuite 指针。
 */
CuSuite* TrackGetSuite(void)
{
    CuSuite* suite = CuSuiteNew();
    SUITE_ADD_TEST(suite, TestTrack_InitInvalidArgs);
    SUITE_ADD_TEST(suite, TestTrack_InitSuccess);
    SUITE_ADD_TEST(suite, TestTrack_LoadValidation);
    SUITE_ADD_TEST(suite, TestTrack_LoadNotFound);
    return suite;
}
