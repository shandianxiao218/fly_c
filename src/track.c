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
    if (strcmp(line, "time_s,lat_deg,lon_deg,h_m,vn_mps,ve_mps,vu_mps") != 0)
    {
        fclose(fp);
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    const size_t expected_columns = 7U;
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

        double values[7];
        status = track_parse_line(trimmed, values, expected_columns);
        if (status != UTILS_ERROR_OK)
        {
            fclose(fp);
            return status;
        }

        track_point_t* point = &sequence->points[count];
        track_zero_timestamp(&point->timestamp);
        point->timestamp.second = values[0];
        point->latitude_deg = values[1];
        point->longitude_deg = values[2];
        point->height_m = values[3];
        point->velocity_north_mps = values[4];
        point->velocity_east_mps = values[5];
        point->velocity_up_mps = values[6];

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
