#ifndef UTILS_MATH_H
#define UTILS_MATH_H

#include "utils_error.h"
#include <stddef.h>

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief 三维向量结构，遵循右手系定义，单位为米。
     */
    typedef struct utils_math_vec3_t
    {
        double x;
        double y;
        double z;
    } utils_math_vec3_t;

    /**
     * @brief 3x3矩阵，按行主序存储，常用于坐标旋转。
     */
    typedef struct utils_math_mat3_t
    {
        double m[3][3];
    } utils_math_mat3_t;

    /**
     * @brief 大地坐标表示，使用弧度纬度/经度与大地高米制。
     */
    typedef struct utils_math_lla_t
    {
        double latitude_rad;
        double longitude_rad;
        double height_m;
    } utils_math_lla_t;

    /**
     * @brief 将角度转换为弧度。
     * @param degrees 输入角度。
     * @return 对应的弧度数值。
     */
    double utils_math_deg_to_rad(double degrees);

    /**
     * @brief 将弧度转换为角度。
     * @param radians 输入弧度。
     * @return 对应的角度数值。
     */
    double utils_math_rad_to_deg(double radians);

    /**
     * @brief 设置向量分量。
     * @param dst 输出向量指针。
     * @param x X分量。
     * @param y Y分量。
     * @param z Z分量。
     */
    void utils_math_vec3_set(utils_math_vec3_t* dst, double x, double y, double z);

    /**
     * @brief 计算向量相加。
     * @param a 输入向量A。
     * @param b 输入向量B。
     * @param result 运算结果。
     */
    void utils_math_vec3_add(const utils_math_vec3_t* a, const utils_math_vec3_t* b,
                             utils_math_vec3_t* result);

    /**
     * @brief 计算向量相减 result = a - b。
     * @param a 输入向量A。
     * @param b 输入向量B。
     * @param result 运算结果。
     */
    void utils_math_vec3_sub(const utils_math_vec3_t* a, const utils_math_vec3_t* b,
                             utils_math_vec3_t* result);

    /**
     * @brief 计算向量点乘。
     * @param a 输入向量A。
     * @param b 输入向量B。
     * @return 两向量的点乘结果。
     */
    double utils_math_vec3_dot(const utils_math_vec3_t* a, const utils_math_vec3_t* b);

    /**
     * @brief 计算向量叉乘 result = a × b。
     * @param a 输入向量A。
     * @param b 输入向量B。
     * @param result 运算结果。
     */
    void utils_math_vec3_cross(const utils_math_vec3_t* a, const utils_math_vec3_t* b,
                               utils_math_vec3_t* result);

    /**
     * @brief 向量按标量缩放。
     * @param a 输入向量A。
     * @param scale 缩放因子。
     * @param result 运算结果。
     */
    void utils_math_vec3_scale(const utils_math_vec3_t* a, double scale, utils_math_vec3_t* result);

    /**
     * @brief 计算向量模平方。
     * @param a 输入向量。
     * @return 向量模平方。
     */
    double utils_math_vec3_norm2(const utils_math_vec3_t* a);

    /**
     * @brief 计算向量模长。
     * @param a 输入向量。
     * @return 向量模。
     */
    double utils_math_vec3_norm(const utils_math_vec3_t* a);

    /**
     * @brief 将向量单位化。
     * @param a 输入向量。
     * @param result 输出单位向量。
     * @return UTILS_ERROR_OK 表示成功，其他错误代码见 utils_error_t。
     */
    utils_error_t utils_math_vec3_normalize(const utils_math_vec3_t* a, utils_math_vec3_t* result);

    /**
     * @brief 计算两向量之间欧氏距离。
     * @param a 输入向量A。
     * @param b 输入向量B。
     * @return 欧氏距离。
     */
    double utils_math_vec3_distance(const utils_math_vec3_t* a, const utils_math_vec3_t* b);

    utils_error_t utils_math_ecef_to_enu(const utils_math_lla_t* ref, const utils_math_vec3_t* ecef,
                                         utils_math_vec3_t* enu);

    /**
     * @brief 构造单位矩阵。
     * @param mat 输出矩阵指针。
     */
    void utils_math_mat3_identity(utils_math_mat3_t* mat);

    /**
     * @brief 计算矩阵转置。
     * @param mat 输入矩阵。
     * @param result 输出矩阵。
     */
    void utils_math_mat3_transpose(const utils_math_mat3_t* mat, utils_math_mat3_t* result);

    /**
     * @brief 进行矩阵乘法 result = lhs * rhs。
     * @param lhs 左操作数。
     * @param rhs 右操作数。
     * @param result 输出矩阵。
     */
    void utils_math_mat3_multiply(const utils_math_mat3_t* lhs, const utils_math_mat3_t* rhs,
                                  utils_math_mat3_t* result);

    /**
     * @brief 计算矩阵与向量乘积。
     * @param mat 输入矩阵。
     * @param vec 输入向量。
     * @param result 输出向量。
     */
    void utils_math_mat3_multiply_vec(const utils_math_mat3_t* mat, const utils_math_vec3_t* vec,
                                      utils_math_vec3_t* result);

    /**
     * @brief 计算矩阵行列式。
     * @param mat 输入矩阵。
     * @return 行列式数值。
     */
    double utils_math_mat3_determinant(const utils_math_mat3_t* mat);

    /**
     * @brief 将大地坐标转换为ECEF坐标。
     * @param lla 输入大地坐标。
     * @param ecef 输出ECEF向量。
     * @return UTILS_ERROR_OK 表示成功，其他错误代码见 utils_error_t。
     */
    utils_error_t utils_math_lla_to_ecef(const utils_math_lla_t* lla, utils_math_vec3_t* ecef);

    /**
     * @brief 将ECEF坐标转换为大地坐标。
     * @param ecef 输入ECEF向量。
     * @param lla 输出大地坐标。
     * @return UTILS_ERROR_OK 表示成功，UTILS_ERROR_NOT_CONVERGED 表示未收敛，其余见 utils_error_t。
     */
    utils_error_t utils_math_ecef_to_lla(const utils_math_vec3_t* ecef, utils_math_lla_t* lla);

    /**
     * @brief 生成ECEF到ENU的旋转矩阵。
     * @param ref 大地坐标参考点。
     * @param rot 输出旋转矩阵。
     * @return UTILS_ERROR_OK 表示成功，其他错误代码见 utils_error_t。
     */
    utils_error_t utils_math_ecef_to_enu_rotation(const utils_math_lla_t* ref,
                                                  utils_math_mat3_t* rot);

#ifdef __cplusplus
}
#endif

#endif
