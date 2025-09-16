#include <string.h>

#include "CuTest.h"
#include "utils_config.h"

static void TestConfig_Defaults(CuTest* tc)
{
    utils_config_t config;
    utils_config_init_defaults(&config);
    CuAssertStrEquals(tc, "./storage", config.storage_root);
    CuAssertIntEquals(tc, LOG_LEVEL_INFO, config.log_level);
    CuAssertIntEquals(tc, -1, config.gpst_utc_leap_override);
    CuAssertIntEquals(tc, 14, config.gpst_minus_bdt);
}

static void TestConfig_LoadFull(CuTest* tc)
{
    utils_config_t config;
    utils_config_init_defaults(&config);
    CuAssertIntEquals(tc, 0, utils_config_load("tests/fixtures/config_full.cfg", &config));
    CuAssertStrEquals(tc, "/var/lib/flyc", config.storage_root);
    CuAssertIntEquals(tc, LOG_LEVEL_WARN, config.log_level);
    CuAssertIntEquals(tc, 19, config.gpst_utc_leap_override);
    CuAssertIntEquals(tc, 13, config.gpst_minus_bdt);
}

static void TestConfig_LoadPartial(CuTest* tc)
{
    utils_config_t config;
    utils_config_init_defaults(&config);
    CuAssertIntEquals(tc, 0, utils_config_load("tests/fixtures/config_partial.cfg", &config));
    CuAssertStrEquals(tc, "./storage", config.storage_root);
    CuAssertIntEquals(tc, LOG_LEVEL_ERROR, config.log_level);
    CuAssertIntEquals(tc, -1, config.gpst_utc_leap_override);
    CuAssertIntEquals(tc, 14, config.gpst_minus_bdt);
}

static void TestConfig_InvalidFile(CuTest* tc)
{
    utils_config_t config;
    utils_config_init_defaults(&config);
    CuAssertIntEquals(tc, -1, utils_config_load("tests/fixtures/missing.cfg", &config));
    CuAssertStrEquals(tc, "./storage", config.storage_root);
    CuAssertIntEquals(tc, LOG_LEVEL_INFO, config.log_level);
}

/**
 * @brief 构建配置模块的测试套件。
 * @return 返回新创建的 CuSuite 指针。
 */
CuSuite* UtilsConfigGetSuite(void)
{
    CuSuite* suite = CuSuiteNew();
    SUITE_ADD_TEST(suite, TestConfig_Defaults);
    SUITE_ADD_TEST(suite, TestConfig_LoadFull);
    SUITE_ADD_TEST(suite, TestConfig_LoadPartial);
    SUITE_ADD_TEST(suite, TestConfig_InvalidFile);
    return suite;
}
