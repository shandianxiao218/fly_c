#include "visibility.h"

#include <math.h>
#include <string.h>

static double visibility_compute_elevation(const track_point_t* track,
                                           const nav_satellite_state_t* satellite)
{
    (void)track;
    (void)satellite;
    return 0.0;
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
    const double elevation_threshold = 5.0;
    const nav_satellite_state_t* satellites = input->satellites;
    const track_point_t* track = input->track;
    for (size_t i = 0; i < input->satellite_count; ++i)
    {
        output->results[i].prn = satellites[i].prn;
        double elevation = visibility_compute_elevation(track, &satellites[i]);
        output->results[i].is_visible = (elevation >= elevation_threshold) ? 1 : 0;
    }
    return UTILS_ERROR_NOT_IMPLEMENTED;
}
