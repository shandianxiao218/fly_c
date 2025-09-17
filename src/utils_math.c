#include "utils_math.h"

#include <float.h>
#include <math.h>
#include <stddef.h>

static const double k_pi = 3.14159265358979323846264338327950288;
static const double k_deg_to_rad = k_pi / 180.0;
static const double k_rad_to_deg = 180.0 / k_pi;
static const double k_wgs84_a = 6378137.0;
static const double k_wgs84_inv_f = 298.257223563;
static const double k_wgs84_f = 1.0 / k_wgs84_inv_f;
static const double k_wgs84_b = k_wgs84_a * (1.0 - k_wgs84_f);
static const double k_wgs84_e2 = 2.0 * k_wgs84_f - k_wgs84_f * k_wgs84_f;
static const double k_wgs84_ep2 = k_wgs84_e2 / (1.0 - k_wgs84_e2);
static const double k_normalize_epsilon = 1e-12;
static const double k_iteration_epsilon = 1e-12;
static const int k_max_iteration = 10;

static int utils_math_is_valid_number(double value) { return isfinite(value) ? 1 : 0; }

double utils_math_deg_to_rad(double degrees) { return degrees * k_deg_to_rad; }

double utils_math_rad_to_deg(double radians) { return radians * k_rad_to_deg; }

void utils_math_vec3_set(utils_math_vec3_t* dst, double x, double y, double z)
{
    if (dst == NULL)
    {
        return;
    }
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

void utils_math_vec3_add(const utils_math_vec3_t* a, const utils_math_vec3_t* b,
                         utils_math_vec3_t* result)
{
    if (a == NULL || b == NULL || result == NULL)
    {
        return;
    }
    result->x = a->x + b->x;
    result->y = a->y + b->y;
    result->z = a->z + b->z;
}

void utils_math_vec3_sub(const utils_math_vec3_t* a, const utils_math_vec3_t* b,
                         utils_math_vec3_t* result)
{
    if (a == NULL || b == NULL || result == NULL)
    {
        return;
    }
    result->x = a->x - b->x;
    result->y = a->y - b->y;
    result->z = a->z - b->z;
}

double utils_math_vec3_dot(const utils_math_vec3_t* a, const utils_math_vec3_t* b)
{
    if (a == NULL || b == NULL)
    {
        return 0.0;
    }
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void utils_math_vec3_cross(const utils_math_vec3_t* a, const utils_math_vec3_t* b,
                           utils_math_vec3_t* result)
{
    if (a == NULL || b == NULL || result == NULL)
    {
        return;
    }
    double cx = a->y * b->z - a->z * b->y;
    double cy = a->z * b->x - a->x * b->z;
    double cz = a->x * b->y - a->y * b->x;
    result->x = cx;
    result->y = cy;
    result->z = cz;
}

void utils_math_vec3_scale(const utils_math_vec3_t* a, double scale, utils_math_vec3_t* result)
{
    if (a == NULL || result == NULL)
    {
        return;
    }
    result->x = a->x * scale;
    result->y = a->y * scale;
    result->z = a->z * scale;
}

double utils_math_vec3_norm2(const utils_math_vec3_t* a)
{
    if (a == NULL)
    {
        return 0.0;
    }
    return utils_math_vec3_dot(a, a);
}

double utils_math_vec3_norm(const utils_math_vec3_t* a) { return sqrt(utils_math_vec3_norm2(a)); }

utils_error_t utils_math_vec3_normalize(const utils_math_vec3_t* a, utils_math_vec3_t* result)
{
    if (a == NULL || result == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    double norm = utils_math_vec3_norm(a);
    if (norm < k_normalize_epsilon)
    {
        return UTILS_ERROR_DEGENERATE_INPUT;
    }
    double inv = 1.0 / norm;
    result->x = a->x * inv;
    result->y = a->y * inv;
    result->z = a->z * inv;
    return UTILS_ERROR_OK;
}

double utils_math_vec3_distance(const utils_math_vec3_t* a, const utils_math_vec3_t* b)
{
    if (a == NULL || b == NULL)
    {
        return 0.0;
    }
    utils_math_vec3_t diff;
    utils_math_vec3_sub(a, b, &diff);
    return utils_math_vec3_norm(&diff);
}

void utils_math_mat3_identity(utils_math_mat3_t* mat)
{
    if (mat == NULL)
    {
        return;
    }
    for (size_t i = 0; i < 3; ++i)
    {
        for (size_t j = 0; j < 3; ++j)
        {
            mat->m[i][j] = (i == j) ? 1.0 : 0.0;
        }
    }
}

void utils_math_mat3_transpose(const utils_math_mat3_t* mat, utils_math_mat3_t* result)
{
    if (mat == NULL || result == NULL)
    {
        return;
    }
    for (size_t i = 0; i < 3; ++i)
    {
        for (size_t j = 0; j < 3; ++j)
        {
            result->m[i][j] = mat->m[j][i];
        }
    }
}

void utils_math_mat3_multiply(const utils_math_mat3_t* lhs, const utils_math_mat3_t* rhs,
                              utils_math_mat3_t* result)
{
    if (lhs == NULL || rhs == NULL || result == NULL)
    {
        return;
    }
    for (size_t i = 0; i < 3; ++i)
    {
        for (size_t j = 0; j < 3; ++j)
        {
            double sum = 0.0;
            for (size_t k = 0; k < 3; ++k)
            {
                sum += lhs->m[i][k] * rhs->m[k][j];
            }
            result->m[i][j] = sum;
        }
    }
}

void utils_math_mat3_multiply_vec(const utils_math_mat3_t* mat, const utils_math_vec3_t* vec,
                                  utils_math_vec3_t* result)
{
    if (mat == NULL || vec == NULL || result == NULL)
    {
        return;
    }
    result->x = mat->m[0][0] * vec->x + mat->m[0][1] * vec->y + mat->m[0][2] * vec->z;
    result->y = mat->m[1][0] * vec->x + mat->m[1][1] * vec->y + mat->m[1][2] * vec->z;
    result->z = mat->m[2][0] * vec->x + mat->m[2][1] * vec->y + mat->m[2][2] * vec->z;
}

double utils_math_mat3_determinant(const utils_math_mat3_t* mat)
{
    if (mat == NULL)
    {
        return 0.0;
    }
    double det = mat->m[0][0] * (mat->m[1][1] * mat->m[2][2] - mat->m[1][2] * mat->m[2][1]) -
                 mat->m[0][1] * (mat->m[1][0] * mat->m[2][2] - mat->m[1][2] * mat->m[2][0]) +
                 mat->m[0][2] * (mat->m[1][0] * mat->m[2][1] - mat->m[1][1] * mat->m[2][0]);
    return det;
}

utils_error_t utils_math_lla_to_ecef(const utils_math_lla_t* lla, utils_math_vec3_t* ecef)
{
    if (lla == NULL || ecef == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    if (!utils_math_is_valid_number(lla->latitude_rad) ||
        !utils_math_is_valid_number(lla->longitude_rad) ||
        !utils_math_is_valid_number(lla->height_m))
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    if (lla->latitude_rad < -k_pi / 2.0 - 1e-9 || lla->latitude_rad > k_pi / 2.0 + 1e-9)
    {
        return UTILS_ERROR_OUT_OF_RANGE;
    }

    double sin_lat = sin(lla->latitude_rad);
    double cos_lat = cos(lla->latitude_rad);
    double sin_lon = sin(lla->longitude_rad);
    double cos_lon = cos(lla->longitude_rad);
    double N = k_wgs84_a / sqrt(1.0 - k_wgs84_e2 * sin_lat * sin_lat);
    double cos_lat_times = cos_lat * (N + lla->height_m);

    ecef->x = cos_lat_times * cos_lon;
    ecef->y = cos_lat_times * sin_lon;
    ecef->z = (N * (1.0 - k_wgs84_e2) + lla->height_m) * sin_lat;
    return UTILS_ERROR_OK;
}

utils_error_t utils_math_ecef_to_lla(const utils_math_vec3_t* ecef, utils_math_lla_t* lla)
{
    if (ecef == NULL || lla == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    if (!utils_math_is_valid_number(ecef->x) || !utils_math_is_valid_number(ecef->y) ||
        !utils_math_is_valid_number(ecef->z))
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    double x = ecef->x;
    double y = ecef->y;
    double z = ecef->z;
    double p = hypot(x, y);
    double lon = atan2(y, x);

    double lat = 0.0;
    double height = 0.0;
    utils_error_t status = UTILS_ERROR_OK;

    if (p < k_normalize_epsilon)
    {
        lat = (z >= 0.0) ? (k_pi / 2.0) : (-k_pi / 2.0);
        height = fabs(z) - k_wgs84_b;
    }
    else
    {
        double theta = atan2(z * k_wgs84_a, p * k_wgs84_b);
        double sin_theta = sin(theta);
        double cos_theta = cos(theta);
        lat = atan2(z + k_wgs84_ep2 * k_wgs84_b * sin_theta * sin_theta * sin_theta,
                    p - k_wgs84_e2 * k_wgs84_a * cos_theta * cos_theta * cos_theta);

        int converged = 0;
        for (int i = 0; i < k_max_iteration; ++i)
        {
            double sin_lat = sin(lat);
            double N = k_wgs84_a / sqrt(1.0 - k_wgs84_e2 * sin_lat * sin_lat);
            height = p / cos(lat) - N;
            double new_lat = atan2(z + N * k_wgs84_e2 * sin_lat, p);
            if (fabs(new_lat - lat) < k_iteration_epsilon)
            {
                lat = new_lat;
                converged = 1;
                break;
            }
            lat = new_lat;
        }
        if (!converged)
        {
            status = UTILS_ERROR_NOT_CONVERGED;
        }
    }

    lla->latitude_rad = lat;
    lla->longitude_rad = lon;
    lla->height_m = height;
    return status;
}

utils_error_t utils_math_ecef_to_enu_rotation(const utils_math_lla_t* ref, utils_math_mat3_t* rot)
{
    if (ref == NULL || rot == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    if (!utils_math_is_valid_number(ref->latitude_rad) ||
        !utils_math_is_valid_number(ref->longitude_rad))
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    if (ref->latitude_rad < -k_pi / 2.0 - 1e-9 || ref->latitude_rad > k_pi / 2.0 + 1e-9)
    {
        return UTILS_ERROR_OUT_OF_RANGE;
    }

    double sin_lat = sin(ref->latitude_rad);
    double cos_lat = cos(ref->latitude_rad);
    double sin_lon = sin(ref->longitude_rad);
    double cos_lon = cos(ref->longitude_rad);

    rot->m[0][0] = -sin_lon;
    rot->m[0][1] = cos_lon;
    rot->m[0][2] = 0.0;

    rot->m[1][0] = -sin_lat * cos_lon;
    rot->m[1][1] = -sin_lat * sin_lon;
    rot->m[1][2] = cos_lat;

    rot->m[2][0] = cos_lat * cos_lon;
    rot->m[2][1] = cos_lat * sin_lon;
    rot->m[2][2] = sin_lat;

    return UTILS_ERROR_OK;
}

utils_error_t utils_math_ecef_to_enu(const utils_math_lla_t* ref, const utils_math_vec3_t* ecef,
                                     utils_math_vec3_t* enu)
{
    if (ref == NULL || ecef == NULL || enu == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    utils_math_mat3_t rot;
    utils_error_t status = utils_math_ecef_to_enu_rotation(ref, &rot);
    if (status != UTILS_ERROR_OK)
    {
        return status;
    }

    utils_math_vec3_t diff;
    utils_math_vec3_set(&diff, ecef->x, ecef->y, ecef->z);
    utils_math_mat3_multiply_vec(&rot, &diff, enu);
    return UTILS_ERROR_OK;
}
