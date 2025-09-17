#include "track.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void track_zero_timestamp(utils_time_point_t* timestamp)
{
    if (timestamp == NULL)
    {
        return;
    }

    timestamp->year = 0;
    timestamp->month = 0;
    timestamp->day = 0;
    timestamp->hour = 0;
    timestamp->minute = 0;
    timestamp->second = 0.0;
}

utils_error_t track_sequence_init(track_sequence_t* sequence, track_point_t* buffer,
                                  size_t capacity)
{
    if (sequence == NULL || buffer == NULL || capacity == 0)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    sequence->points = buffer;
    sequence->capacity = capacity;
    sequence->count = 0U;
    return UTILS_ERROR_OK;
}

utils_error_t track_sequence_reset(track_sequence_t* sequence)
{
    if (sequence == NULL || sequence->points == NULL || sequence->capacity == 0)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    sequence->count = 0U;
    return UTILS_ERROR_OK;
}

static double track_lerp(double a, double b, double ratio) { return a + (b - a) * ratio; }

static utils_error_t track_parse_line(char* line, double* values, size_t expected_columns)
{
    if (line == NULL || values == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    size_t column_index = 0U;
    char* token = strtok(line, ",");
    while (token != NULL && column_index < expected_columns)
    {
        while (*token == ' ' || *token == '\t')
        {
            ++token;
        }
        char* end_ptr = token + strlen(token);
        while (end_ptr > token && (end_ptr[-1] == ' ' || end_ptr[-1] == '\t'))
        {
            --end_ptr;
        }
        *end_ptr = '\0';
        if (*token == '\0')
        {
            return UTILS_ERROR_INVALID_ARGUMENT;
        }

        char* parse_end = NULL;
        double value = strtod(token, &parse_end);
        while (parse_end != NULL && *parse_end != '\0')
        {
            if (*parse_end != ' ' && *parse_end != '\t')
            {
                break;
            }
            ++parse_end;
        }
        if (parse_end == token || (parse_end != NULL && *parse_end != '\0'))
        {
            return UTILS_ERROR_INVALID_ARGUMENT;
        }

        values[column_index] = value;
        ++column_index;
        token = strtok(NULL, ",");
    }

    if (column_index != expected_columns)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    if (strtok(NULL, ",") != NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    return UTILS_ERROR_OK;
}

utils_error_t track_sequence_load_csv(const char* file_path, track_sequence_t* sequence)
{
    if (file_path == NULL || sequence == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    if (sequence->points == NULL || sequence->capacity == 0)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    if (file_path[0] == '\0')
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    FILE* fp = fopen(file_path, "r");
    if (fp == NULL)
    {
        return UTILS_ERROR_NOT_FOUND;
    }

    utils_error_t status = track_sequence_reset(sequence);
    if (status != UTILS_ERROR_OK)
    {
        fclose(fp);
        return status;
    }

    char line[256];
    if (fgets(line, sizeof(line), fp) == NULL)
    {
        fclose(fp);
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    size_t header_len = strcspn(line, "\r\n");
    line[header_len] = '\0';
    if (strcmp(line,
               "time_s,lat_deg,lon_deg,h_m,pitch_deg,roll_deg,yaw_deg,vn_mps,ve_mps,vu_mps") != 0)
    {
        fclose(fp);
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    const size_t expected_columns = 10U;
    size_t count = 0U;
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        size_t len = strcspn(line, "\r\n");
        line[len] = '\0';

        char* trimmed = line;
        while (*trimmed == ' ' || *trimmed == '\t')
        {
            ++trimmed;
        }
        if (*trimmed == '\0')
        {
            continue;
        }

        if (count >= sequence->capacity)
        {
            fclose(fp);
            return UTILS_ERROR_OUT_OF_RANGE;
        }

        double values[10];
        status = track_parse_line(trimmed, values, expected_columns);
        if (status != UTILS_ERROR_OK)
        {
            fclose(fp);
            return status;
        }
        if (count > 0U && values[0] <= sequence->points[count - 1U].timestamp.second)
        {
            fclose(fp);
            return UTILS_ERROR_INVALID_ARGUMENT;
        }

        track_point_t* point = &sequence->points[count];
        track_zero_timestamp(&point->timestamp);
        point->timestamp.second = values[0];
        point->latitude_deg = values[1];
        point->longitude_deg = values[2];
        point->height_m = values[3];
        point->pitch_deg = values[4];
        point->roll_deg = values[5];
        point->yaw_deg = values[6];
        point->velocity_north_mps = values[7];
        point->velocity_east_mps = values[8];
        point->velocity_up_mps = values[9];

        ++count;
        sequence->count = count;
    }

    fclose(fp);
    if (sequence->count == 0U)
    {
        return UTILS_ERROR_NOT_FOUND;
    }
    return UTILS_ERROR_OK;
}

utils_error_t track_sequence_sample(const track_sequence_t* sequence, double time_seconds,
                                    track_point_t* output)
{
    if (sequence == NULL || output == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    if (sequence->points == NULL || sequence->count == 0U)
    {
        return UTILS_ERROR_NOT_FOUND;
    }

    const track_point_t* points = sequence->points;
    size_t count = sequence->count;

    if (time_seconds <= points[0].timestamp.second)
    {
        *output = points[0];
        output->timestamp.second = time_seconds;
        return UTILS_ERROR_OK;
    }
    if (time_seconds >= points[count - 1U].timestamp.second)
    {
        *output = points[count - 1U];
        output->timestamp.second = time_seconds;
        return UTILS_ERROR_OK;
    }

    size_t upper = 1U;
    while (upper < count && points[upper].timestamp.second < time_seconds)
    {
        ++upper;
    }

    const track_point_t* next = &points[upper];
    const track_point_t* prev = &points[upper - 1U];
    double span = next->timestamp.second - prev->timestamp.second;
    double ratio = 0.0;
    if (span > 0.0)
    {
        ratio = (time_seconds - prev->timestamp.second) / span;
        if (ratio < 0.0)
        {
            ratio = 0.0;
        }
        else if (ratio > 1.0)
        {
            ratio = 1.0;
        }
    }

    *output = *prev;
    output->timestamp.second = time_seconds;
    output->latitude_deg = track_lerp(prev->latitude_deg, next->latitude_deg, ratio);
    output->longitude_deg = track_lerp(prev->longitude_deg, next->longitude_deg, ratio);
    output->height_m = track_lerp(prev->height_m, next->height_m, ratio);
    output->pitch_deg = track_lerp(prev->pitch_deg, next->pitch_deg, ratio);
    output->roll_deg = track_lerp(prev->roll_deg, next->roll_deg, ratio);
    output->yaw_deg = track_lerp(prev->yaw_deg, next->yaw_deg, ratio);
    output->velocity_north_mps =
        track_lerp(prev->velocity_north_mps, next->velocity_north_mps, ratio);
    output->velocity_east_mps = track_lerp(prev->velocity_east_mps, next->velocity_east_mps, ratio);
    output->velocity_up_mps = track_lerp(prev->velocity_up_mps, next->velocity_up_mps, ratio);

    return UTILS_ERROR_OK;
}
