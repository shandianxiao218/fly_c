#include "visibility.h"

#include <string.h>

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
    for (size_t i = 0; i < input->satellite_count; ++i)
    {
        output->results[i].prn = input->satellites[i].prn;
        output->results[i].is_visible = 0;
    }
    return UTILS_ERROR_NOT_IMPLEMENTED;
}
