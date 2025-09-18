/**
 * @file utils_math.h
 * @brief 常用数学与地理坐标变换工具。
 */
#ifndef UTILS_MATH_H
#define UTILS_MATH_H

#include "utils_error.h"
#include <stddef.h>

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief 三维向量（右手坐标系，单位米）。
     */
    typedef struct utils_math_vec3_t
    {
        double x;
        double y;
        double z;
    } utils_math_vec3_t;

    /**
     * @brief 3x3 矩阵，按行存储，用于旋转/线性变换。
     */
    typedef struct utils_math_mat3_t
    {
        double m[3][3];
    } utils_math_mat3_t;

    /**
     * @brief 大地坐标（纬度/经度单位为弧度，高程米）。
     */
    typedef struct utils_math_lla_t
    {
        double latitude_rad;
        double longitude_rad;
        double height_m;
    } utils_math_lla_t;

    /**
     * @brief 角度转弧度。
     * @param degrees 角度。
     * @return 弧度值。
     */
    double utils_math_deg_to_rad(double degrees);

    /**
     * @brief 弧度转角度。
      * @param radians 弧度。
      * @return 角度值。
      */
    double utils_math_rad_to_deg(double radians);

    /**
     * @brief 设置三维向量。
     * @param dst 目标向量。
     * @param x X 分量。
     * @param y Y 分量。
     * @param z Z 分量。
     */
    void utils_math_vec3_set(utils_math_vec3_t* dst, double x, double y, double z);

    /**
     * @brief 三维向量相加 result = a + b。
     */
    void utils_math_vec3_add(const utils_math_vec3_t* a, const utils_math_vec3_t* b,
                             utils_math_vec3_t* result);

    /**
     * @brief 三维向量相减 result = a - b。
     */
    void utils_math_vec3_sub(const utils_math_vec3_t* a, const utils_math_vec3_t* b,
                             utils_math_vec3_t* result);

    /**
     * @brief 三维向量点积。
     * @return 点积标量。
     */
    double utils_math_vec3_dot(const utils_math_vec3_t* a, const utils_math_vec3_t* b);

    /**
     * @brief 三维向量叉积 result = a × b。
     */
    void utils_math_vec3_cross(const utils_math_vec3_t* a, const utils_math_vec3_t* b,
                               utils_math_vec3_t* result);

    /**
     * @brief 三维向量数乘。
     */
    void utils_math_vec3_scale(const utils_math_vec3_t* a, double scale, utils_math_vec3_t* result);

    /**
     * @brief 向量模长平方。
     */
    double utils_math_vec3_norm2(const utils_math_vec3_t* a);

    /**
     * @brief 向量模长。
     */
    double utils_math_vec3_norm(const utils_math_vec3_t* a);

    /**
     * @brief 向量单位化。
     * @param a 输入向量。
     * @param result 单位向量输出。
     * @return UTILS_ERROR_OK 表示成功；零向量返回 UTILS_ERROR_DEGENERATE_INPUT。
     */
    utils_error_t utils_math_vec3_normalize(const utils_math_vec3_t* a, utils_math_vec3_t* result);

    /**
     * @brief 两个向量的欧氏距离。
     */
    double utils_math_vec3_distance(const utils_math_vec3_t* a, const utils_math_vec3_t* b);

    /**
     * @brief ECEF 到 ENU 的坐标变换。
     * @param ref 参考 LLA。
     * @param ecef 输入 ECEF。
     * @param enu 输出 ENU。
     * @return UTILS_ERROR_OK 表示成功；参数非法返回错误码。
     */
    utils_error_t utils_math_ecef_to_enu(const utils_math_lla_t* ref, const utils_math_vec3_t* ecef,
                                         utils_math_vec3_t* enu);

    /**
     * @brief 设置单位矩阵。
     */
    void utils_math_mat3_identity(utils_math_mat3_t* mat);

    /**
     * @brief 计算矩阵转置。
     */
    void utils_math_mat3_transpose(const utils_math_mat3_t* mat, utils_math_mat3_t* result);

    /**
     * @brief 矩阵乘法 result = lhs * rhs。
     */
    void utils_math_mat3_multiply(const utils_math_mat3_t* lhs, const utils_math_mat3_t* rhs,
                                  utils_math_mat3_t* result);

    /**
     * @brief 矩阵与向量乘法。
     */
    void utils_math_mat3_multiply_vec(const utils_math_mat3_t* mat, const utils_math_vec3_t* vec,
                                      utils_math_vec3_t* result);

    /**
     * @brief 计算 3x3 矩阵行列式。
     */
    double utils_math_mat3_determinant(const utils_math_mat3_t* mat);

    /**
     * @brief LLA 转换为 ECEF。
     * @param lla 大地坐标。
     * @param ecef 输出 ECEF。
     * @return UTILS_ERROR_OK 表示成功；否则返回错误码。
     */
    utils_error_t utils_math_lla_to_ecef(const utils_math_lla_t* lla, utils_math_vec3_t* ecef);

    /**
     * @brief ECEF 转换为 LLA。
     * @param ecef 输入 ECEF。
     * @param lla 输出 LLA。
     * @return UTILS_ERROR_OK 表示成功；未收敛返回 UTILS_ERROR_NOT_CONVERGED。
     */
    utils_error_t utils_math_ecef_to_lla(const utils_math_vec3_t* ecef, utils_math_lla_t* lla);

    /**
     * @brief 计算 ECEF→ENU 的旋转矩阵。
     * @param ref 参考 LLA。
     * @param rot 输出旋转矩阵。
     * @return UTILS_ERROR_OK 表示成功；否则返回错误码。
     */
    utils_error_t utils_math_ecef_to_enu_rotation(const utils_math_lla_t* ref,
                                                  utils_math_mat3_t* rot);

#ifdef __cplusplus
}
#endif

#endif

