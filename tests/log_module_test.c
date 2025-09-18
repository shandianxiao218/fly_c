#include <stdio.h>
#include <string.h>

#include "CuTest.h"
#include "log.h"

extern CuSuite* UtilsConfigGetSuite(void);
extern CuSuite* UtilsTimeGetSuite(void);
extern CuSuite* UtilsMathGetSuite(void);
extern CuSuite* UtilsErrorGetSuite(void);
extern CuSuite* NavGetSuite(void);
extern CuSuite* TrackGetSuite(void);
extern CuSuite* VisibilityGetSuite(void);
extern CuSuite* SignalGetSuite(void);
extern CuSuite* DataIntegrationGetSuite(void);
extern CuSuite* VizGetSuite(void);

static size_t read_stream_content(FILE* stream, char* buffer, size_t size)
{
    if (stream == NULL || buffer == NULL || size == 0)
    {
        return 0;
    }

    fflush(stream);
    fseek(stream, 0, SEEK_SET);
    size_t length = fread(buffer, 1, size - 1, stream);
    buffer[length] = '\0';
    fseek(stream, 0, SEEK_END);
    return length;
}

static void TestLog_DefaultLevel(CuTest* tc)
{
    log_set_stream(NULL);
    log_set_level(LOG_LEVEL_DEBUG);
    CuAssertIntEquals(tc, LOG_LEVEL_DEBUG, log_get_level());
}

static void TestLog_StreamAndFiltering(CuTest* tc)
{
    FILE* capture = tmpfile();
    CuAssertPtrNotNull(tc, capture);

    log_set_stream(capture);
    log_set_level(LOG_LEVEL_WARN);

    log_message(LOG_LEVEL_INFO, "信息内容不应该被打印");

    char buffer[256];
    size_t length = read_stream_content(capture, buffer, sizeof(buffer));
    CuAssertIntEquals(tc, 0, length);

    log_message(LOG_LEVEL_ERROR, "错误信息应被打印");
    length = read_stream_content(capture, buffer, sizeof(buffer));
    CuAssertTrue(tc, strstr(buffer, "错误信息") != NULL);

    fclose(capture);
    log_set_stream(NULL);
    log_set_level(LOG_LEVEL_DEBUG);
}

/**
 * @brief 构建日志模块的测试套件。
 * @return 返回新创建的 CuSuite 指针。
 */
CuSuite* LogModuleGetSuite(void)
{
    CuSuite* suite = CuSuiteNew();
    SUITE_ADD_TEST(suite, TestLog_DefaultLevel);
    SUITE_ADD_TEST(suite, TestLog_StreamAndFiltering);
    return suite;
}

/**
 * @brief 运行 CuTest 测试，打印概括和详细结果。
 * @return 返回状态码，0 表示成功。
 */
int main(void)
{
    CuString* output = CuStringNew();
    CuSuite* suite = CuSuiteNew();

    CuSuiteAddSuite(suite, LogModuleGetSuite());
    CuSuiteAddSuite(suite, UtilsConfigGetSuite());
    CuSuiteAddSuite(suite, UtilsTimeGetSuite());
    CuSuiteAddSuite(suite, UtilsMathGetSuite());
    CuSuiteAddSuite(suite, UtilsErrorGetSuite());
    CuSuiteAddSuite(suite, NavGetSuite());
    CuSuiteAddSuite(suite, TrackGetSuite());
    CuSuiteAddSuite(suite, VisibilityGetSuite());
    CuSuiteAddSuite(suite, SignalGetSuite());
    CuSuiteAddSuite(suite, DataIntegrationGetSuite());
    CuSuiteAddSuite(suite, VizGetSuite());

    CuSuiteRun(suite);
    CuSuiteSummary(suite, output);
    CuSuiteDetails(suite, output);

    printf("%s\n", output->buffer);

    CuSuiteDelete(suite);
    CuStringDelete(output);
    return 0;
}
