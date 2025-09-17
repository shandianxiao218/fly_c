#include "visibility.h"

#include <math.h>
#include <string.h>

static double visibility_compute_elevation(const track_point_t* track,
                                           const nav_satellite_state_t* satellite)
{
    if (track == NULL || satellite == NULL)
    {
        return -90.0;
    }

    utils_math_lla_t ref;
    ref.latitude_rad = utils_math_deg_to_rad(track->latitude_deg);
    ref.longitude_rad = utils_math_deg_to_rad(track->longitude_deg);
    ref.height_m = track->height_m;

    utils_math_vec3_t track_ecef;
    if (utils_math_lla_to_ecef(&ref, &track_ecef) != UTILS_ERROR_OK)
    {
        return -90.0;
    }

    utils_math_vec3_t satellite_ecef;
    utils_math_vec3_set(&satellite_ecef, satellite->position_ecef[0], satellite->position_ecef[1],
                        satellite->position_ecef[2]);

    utils_math_vec3_t diff;
    utils_math_vec3_sub(&satellite_ecef, &track_ecef, &diff);

    utils_math_mat3_t rot;
    if (utils_math_ecef_to_enu_rotation(&ref, &rot) != UTILS_ERROR_OK)
    {
        return -90.0;
    }

    utils_math_vec3_t enu_position;
    utils_math_mat3_multiply_vec(&rot, &diff, &enu_position);

    double horizontal = sqrt(enu_position.x * enu_position.x + enu_position.y * enu_position.y);
    double elevation_rad = atan2(enu_position.z, horizontal);
    return utils_math_rad_to_deg(elevation_rad);
}

static utils_error_t visibility_validate(const visibility_input_t* input,
                                         visibility_output_t* output)
{
    if (input == NULL || output == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    if (input->track == NULL || input->track_count == 0U)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    if (input->satellites == NULL || input->satellite_count == 0U)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    if (output->results == NULL || output->capacity < input->satellite_count)
    {
        return UTILS_ERROR_OUT_OF_RANGE;
    }
    if (!isfinite(input->elevation_threshold_deg))
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    if (input->elevation_threshold_deg < 0.0)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    return UTILS_ERROR_OK;
}

utils_error_t visibility_eval(const visibility_input_t* input, visibility_output_t* output)
{
    utils_error_t status = visibility_validate(input, output);
    if (status != UTILS_ERROR_OK)
    {
        return status;
    }

    memset(output->results, 0, sizeof(visibility_result_t) * output->capacity);
    output->count = input->satellite_count;
    double elevation_threshold = input->elevation_threshold_deg;
    if (elevation_threshold <= 0.0)
    {
        elevation_threshold = VISIBILITY_DEFAULT_ELEVATION_THRESHOLD_DEG;
    }
    const nav_satellite_state_t* satellites = input->satellites;
    const track_point_t* track = input->track;
    for (size_t i = 0; i < input->satellite_count; ++i)
    {
        output->results[i].prn = satellites[i].prn;
        double elevation = visibility_compute_elevation(track, &satellites[i]);
        output->results[i].is_visible = (elevation >= elevation_threshold) ? 1 : 0;
    }
    return UTILS_ERROR_OK;
}
