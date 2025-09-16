#include "CuTest.h"
#include "utils_error.h"

static void TestError_StringBasic(CuTest* tc)
{
    CuAssertStrEquals(tc, "成功", utils_error_to_string(UTILS_ERROR_OK));
    CuAssertStrEquals(tc, "输入退化", utils_error_to_string(UTILS_ERROR_DEGENERATE_INPUT));
}

static void TestError_StringUnknown(CuTest* tc)
{
    CuAssertStrEquals(tc, "未分类错误", utils_error_to_string((utils_error_t)99));
}

/**
 * @brief 错误码工具测试套件。
 * @return 新创建的 CuSuite 指针。
 */
CuSuite* UtilsErrorGetSuite(void)
{
    CuSuite* suite = CuSuiteNew();
    SUITE_ADD_TEST(suite, TestError_StringBasic);
    SUITE_ADD_TEST(suite, TestError_StringUnknown);
    return suite;
}
