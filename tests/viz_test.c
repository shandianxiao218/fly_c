#include "CuTest.h"
#include "viz.h"

#include <stdio.h>
#include <string.h>

static void TestViz_InvalidArgs(CuTest* tc)
{
    viz_record_t recs[1];
    memset(recs, 0, sizeof(recs));
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, viz_export_csv(NULL, recs, 1));
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, viz_export_csv("build/v.csv", NULL, 1));
    /* time 不能为空 */
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, viz_export_csv("build/v.csv", recs, 1));
}

static void TestViz_WriteAndReadback(CuTest* tc)
{
    const char* path = "build/test_viz.csv";

    viz_record_t recs[2];
    recs[0].time = "t0";
    recs[0].sat = 6;
    recs[0].visible = 1;
    recs[0].az_deg = 123.4567;
    recs[0].el_deg = 7.89;
    recs[0].rx_p_dbm = -130.05;
    recs[0].quality = SIGNAL_QUALITY_FAIR;
    recs[0].nav_sp3_err_m = 4.3219;

    recs[1].time = "t1";
    recs[1].sat = 7;
    recs[1].visible = 0;
    recs[1].az_deg = 10.0;
    recs[1].el_deg = 20.0;
    recs[1].rx_p_dbm = -125.0;
    recs[1].quality = SIGNAL_QUALITY_GOOD;
    recs[1].nav_sp3_err_m = 0.0;

    CuAssertIntEquals(tc, UTILS_ERROR_OK, viz_export_csv(path, recs, 2));

    FILE* fp = fopen(path, "rb");
    CuAssertPtrNotNull(tc, fp);
    char line[256];

    /* header */
    CuAssertPtrNotNull(tc, fgets(line, sizeof(line), fp));
    CuAssertStrEquals(tc, "time,sat,visible,az_deg,el_deg,rx_p_dbm,quality,nav_sp3_err_m\n", line);

    /* row 0 */
    CuAssertPtrNotNull(tc, fgets(line, sizeof(line), fp));
    CuAssertStrEquals(tc, "t0,6,1,123.457,7.890,-130.1,FAIR,4.322\n", line);

    /* row 1 */
    CuAssertPtrNotNull(tc, fgets(line, sizeof(line), fp));
    CuAssertStrEquals(tc, "t1,7,0,10.000,20.000,-125.0,GOOD,0.000\n", line);

    fclose(fp);
}

static void TestViz_ValidateCsv(CuTest* tc)
{
    /* 先写出一份合法 CSV 再验证 */
    const char* path = "build/test_viz_validate.csv";
    viz_record_t recs[1];
    recs[0].time = "t";
    recs[0].sat = 9;
    recs[0].visible = 1;
    recs[0].az_deg = 1.0;
    recs[0].el_deg = 2.0;
    recs[0].rx_p_dbm = -129.9;
    recs[0].quality = SIGNAL_QUALITY_GOOD;
    recs[0].nav_sp3_err_m = 0.1;
    CuAssertIntEquals(tc, UTILS_ERROR_OK, viz_export_csv(path, recs, 1));
    CuAssertIntEquals(tc, UTILS_ERROR_OK, viz_csv_validate_file(path));

    /* 写出一份非法 CSV（质量非法） */
    const char* bad = "build/test_viz_bad.csv";
    FILE* fp = fopen(bad, "wb");
    CuAssertPtrNotNull(tc, fp);
    fputs("time,sat,visible,az_deg,el_deg,rx_p_dbm,quality,nav_sp3_err_m\n", fp);
    fputs("t,1,0,0.0,0.0,-130.0,UNKNOWN,0.0\n", fp);
    fclose(fp);
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, viz_csv_validate_file(bad));
}

static void TestViz_RenderPlaceholders(CuTest* tc)
{
    viz_record_t rec = {0};
    rec.time = "t";
    rec.sat = 1;
    rec.visible = 1;
    rec.quality = SIGNAL_QUALITY_GOOD;

    /* 参数校验 */
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, viz_render_timelines(NULL, &rec, 1));
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, viz_render_3d_scene(NULL, &rec, 1));
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, viz_render_timelines("out", NULL, 1));
    CuAssertIntEquals(tc, UTILS_ERROR_INVALID_ARGUMENT, viz_render_3d_scene("out", NULL, 1));

    /* 占位返回 */
    CuAssertIntEquals(tc, UTILS_ERROR_NOT_IMPLEMENTED, viz_render_timelines("out", &rec, 1));
    CuAssertIntEquals(tc, UTILS_ERROR_NOT_IMPLEMENTED, viz_render_3d_scene("out", &rec, 1));
}

CuSuite* VizGetSuite(void)
{
    CuSuite* suite = CuSuiteNew();
    SUITE_ADD_TEST(suite, TestViz_InvalidArgs);
    SUITE_ADD_TEST(suite, TestViz_WriteAndReadback);
    SUITE_ADD_TEST(suite, TestViz_ValidateCsv);
    SUITE_ADD_TEST(suite, TestViz_RenderPlaceholders);
    return suite;
}
