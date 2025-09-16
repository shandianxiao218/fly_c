#include <math.h>

#include "CuTest.h"
#include "utils_math.h"

static void TestMath_Vec3Operations(CuTest* tc)
{
    utils_math_vec3_t a;
    utils_math_vec3_t b;
    utils_math_vec3_t result;
    utils_math_vec3_set(&a, 1.0, 2.0, 3.0);
    utils_math_vec3_set(&b, -4.0, 5.0, 6.0);

    utils_math_vec3_add(&a, &b, &result);
    CuAssertDblEquals(tc, -3.0, result.x, 1e-12);
    CuAssertDblEquals(tc, 7.0, result.y, 1e-12);
    CuAssertDblEquals(tc, 9.0, result.z, 1e-12);

    utils_math_vec3_sub(&a, &b, &result);
    CuAssertDblEquals(tc, 5.0, result.x, 1e-12);
    CuAssertDblEquals(tc, -3.0, result.y, 1e-12);
    CuAssertDblEquals(tc, -3.0, result.z, 1e-12);

    double dot = utils_math_vec3_dot(&a, &b);
    CuAssertDblEquals(tc, 24.0, dot, 1e-12);

    utils_math_vec3_cross(&a, &b, &result);
    CuAssertDblEquals(tc, -3.0, result.x, 1e-12);
    CuAssertDblEquals(tc, -18.0, result.y, 1e-12);
    CuAssertDblEquals(tc, 13.0, result.z, 1e-12);

    CuAssertDblEquals(tc, sqrt(14.0), utils_math_vec3_norm(&a), 1e-12);
    CuAssertDblEquals(tc, 14.0, utils_math_vec3_norm2(&a), 1e-12);

    CuAssertIntEquals(tc, UTILS_ERROR_OK, utils_math_vec3_normalize(&a, &result));
    CuAssertDblEquals(tc, 1.0, utils_math_vec3_norm(&result), 1e-12);
}

static void TestMath_Vec3NormalizeZero(CuTest* tc)
{
    utils_math_vec3_t zero = {0.0, 0.0, 0.0};
    utils_math_vec3_t out;
    CuAssertIntEquals(tc, UTILS_ERROR_DEGENERATE_INPUT, utils_math_vec3_normalize(&zero, &out));
}

static void TestMath_LlaToEcefEquatorAndPole(CuTest* tc)
{
    utils_math_lla_t lla_equator = {0.0, 0.0, 0.0};
    utils_math_vec3_t ecef;
    CuAssertIntEquals(tc, UTILS_ERROR_OK, utils_math_lla_to_ecef(&lla_equator, &ecef));
    CuAssertDblEquals(tc, 6378137.0, ecef.x, 1e-6);
    CuAssertDblEquals(tc, 0.0, ecef.y, 1e-9);
    CuAssertDblEquals(tc, 0.0, ecef.z, 1e-6);

    utils_math_lla_t lla_pole = {utils_math_deg_to_rad(90.0), utils_math_deg_to_rad(45.0), 10.0};
    CuAssertIntEquals(tc, UTILS_ERROR_OK, utils_math_lla_to_ecef(&lla_pole, &ecef));
    CuAssertDblEquals(tc, 0.0, ecef.x, 1e-5);
    CuAssertDblEquals(tc, 0.0, ecef.y, 1e-5);
    double expected_z = 6356752.3142451793 + 10.0;
    CuAssertDblEquals(tc, expected_z, ecef.z, 1e-6);
}

static void TestMath_LlaEcefRoundtrip(CuTest* tc)
{
    utils_math_lla_t lla = {utils_math_deg_to_rad(35.0), utils_math_deg_to_rad(120.0), 1200.0};
    utils_math_vec3_t ecef;
    utils_math_lla_t recovered;

    CuAssertIntEquals(tc, UTILS_ERROR_OK, utils_math_lla_to_ecef(&lla, &ecef));
    CuAssertIntEquals(tc, UTILS_ERROR_OK, utils_math_ecef_to_lla(&ecef, &recovered));

    CuAssertDblEquals(tc, lla.latitude_rad, recovered.latitude_rad, 1e-12);
    CuAssertDblEquals(tc, lla.longitude_rad, recovered.longitude_rad, 1e-12);
    CuAssertDblEquals(tc, lla.height_m, recovered.height_m, 1e-6);
}

static void TestMath_EnuRotationProperties(CuTest* tc)
{
    utils_math_lla_t ref = {utils_math_deg_to_rad(30.0), utils_math_deg_to_rad(100.0), 0.0};
    utils_math_mat3_t rot;
    CuAssertIntEquals(tc, UTILS_ERROR_OK, utils_math_ecef_to_enu_rotation(&ref, &rot));

    utils_math_mat3_t transpose;
    utils_math_mat3_transpose(&rot, &transpose);
    utils_math_mat3_t product;
    utils_math_mat3_multiply(&rot, &transpose, &product);

    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            double expected = (i == j) ? 1.0 : 0.0;
            CuAssertDblEquals(tc, expected, product.m[i][j], 1e-12);
        }
    }

    utils_math_lla_t ref_equator = {0.0, 0.0, 0.0};
    CuAssertIntEquals(tc, UTILS_ERROR_OK, utils_math_ecef_to_enu_rotation(&ref_equator, &rot));
    utils_math_vec3_t delta = {0.0, 100.0, 0.0};
    utils_math_vec3_t enu;
    utils_math_mat3_multiply_vec(&rot, &delta, &enu);
    CuAssertDblEquals(tc, 100.0, enu.x, 1e-9);
    CuAssertDblEquals(tc, 0.0, enu.y, 1e-9);
    CuAssertDblEquals(tc, 0.0, enu.z, 1e-9);
}

/**
 * @brief 数学工具库测试套件。
 * @return 新创建的CuSuite指针。
 */
CuSuite* UtilsMathGetSuite(void)
{
    CuSuite* suite = CuSuiteNew();
    SUITE_ADD_TEST(suite, TestMath_Vec3Operations);
    SUITE_ADD_TEST(suite, TestMath_Vec3NormalizeZero);
    SUITE_ADD_TEST(suite, TestMath_LlaToEcefEquatorAndPole);
    SUITE_ADD_TEST(suite, TestMath_LlaEcefRoundtrip);
    SUITE_ADD_TEST(suite, TestMath_EnuRotationProperties);
    return suite;
}
