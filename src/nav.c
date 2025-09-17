#include "nav.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static utils_error_t nav_parse_prn(const char* line, int* prn)
{
    if (line == NULL || prn == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    if (strlen(line) < 3U)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    char digits[4] = {0};
    digits[0] = line[1];
    digits[1] = line[2];
    digits[2] = line[3];

    *prn = (int)strtol(digits, NULL, 10);
    if (*prn <= 0)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    return UTILS_ERROR_OK;
}

static void nav_replace_d_with_e(char* buffer)
{
    if (buffer == NULL)
    {
        return;
    }

    for (char* cursor = buffer; *cursor != '\0'; ++cursor)
    {
        if (*cursor == 'D' || *cursor == 'd')
        {
            *cursor = 'E';
        }
    }
}

static void nav_zero_state(nav_satellite_state_t* state)
{
    if (state == NULL)
    {
        return;
    }

    state->prn = 0;
    memset(&state->epoch, 0, sizeof(state->epoch));
    memset(state->position_ecef, 0, sizeof(state->position_ecef));
    memset(state->velocity_ecef, 0, sizeof(state->velocity_ecef));
}

static utils_error_t nav_parse_line_values(const char* line, size_t expected, double* values)
{
    if (line == NULL || values == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    size_t len = strlen(line);
    while (len > 0U && (line[len - 1] == '\n' || line[len - 1] == '\r'))
    {
        --len;
    }

    const size_t field_width = 19U;
    size_t offset = 0U;
    if (len >= 4U && strncmp(line, "    ", 4U) == 0)
    {
        offset = 4U;
    }

    for (size_t i = 0; i < expected; ++i)
    {
        if (offset >= len)
        {
            return UTILS_ERROR_INVALID_ARGUMENT;
        }

        size_t end = offset + field_width;
        if (end > len)
        {
            if (i + 1U < expected)
            {
                return UTILS_ERROR_INVALID_ARGUMENT;
            }
            end = len;
        }

        size_t slice_length = end - offset;
        if (slice_length == 0U)
        {
            return UTILS_ERROR_INVALID_ARGUMENT;
        }

        char field[32];
        if (slice_length >= sizeof(field))
        {
            slice_length = sizeof(field) - 1U;
        }
        memcpy(field, line + offset, slice_length);
        field[slice_length] = '\0';
        nav_replace_d_with_e(field);

        char* trimmed = field;
        while (*trimmed == ' ')
        {
            ++trimmed;
        }
        if (*trimmed == '\0')
        {
            return UTILS_ERROR_INVALID_ARGUMENT;
        }

        char* parse_end = NULL;
        double value = strtod(trimmed, &parse_end);
        if (parse_end == trimmed)
        {
            return UTILS_ERROR_INVALID_ARGUMENT;
        }
        values[i] = value;
        offset += field_width;
    }

    return UTILS_ERROR_OK;
}

utils_error_t nav_ephemeris_store_init(nav_ephemeris_store_t* store, nav_ephemeris_t* buffer,
                                       size_t capacity)
{
    if (store == NULL || buffer == NULL || capacity == 0)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    store->entries = buffer;
    store->capacity = capacity;
    store->count = 0U;
    return UTILS_ERROR_OK;
}

utils_error_t nav_ephemeris_store_reset(nav_ephemeris_store_t* store)
{
    if (store == NULL || store->entries == NULL || store->capacity == 0)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    store->count = 0U;
    return UTILS_ERROR_OK;
}

utils_error_t nav_load_broadcast_ephemeris(const char* file_path, nav_ephemeris_store_t* store)
{
    if (file_path == NULL || store == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    if (store->entries == NULL || store->capacity == 0)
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

    store->count = 0U;
    char line[256];
    int header_done = 0;

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (!header_done)
        {
            if (strstr(line, "END OF HEADER") != NULL)
            {
                header_done = 1;
            }
            continue;
        }

        if (line[0] == '\0' || line[0] == '\n' || line[0] == '\r')
        {
            continue;
        }

        char record[8][256];
        strncpy(record[0], line, sizeof(record[0]) - 1);
        record[0][sizeof(record[0]) - 1] = '\0';

        for (size_t idx = 1; idx < 8; ++idx)
        {
            if (fgets(record[idx], sizeof(record[idx]), fp) == NULL)
            {
                fclose(fp);
                return UTILS_ERROR_INVALID_ARGUMENT;
            }
        }

        if (record[0][0] != 'G' && record[0][0] != 'C')
        {
            continue;
        }

        if (store->count >= store->capacity)
        {
            fclose(fp);
            return UTILS_ERROR_OUT_OF_RANGE;
        }

        nav_ephemeris_t* eph = &store->entries[store->count];
        int prn = 0;
        utils_error_t status = nav_parse_prn(record[0], &prn);
        if (status != UTILS_ERROR_OK)
        {
            fclose(fp);
            return status;
        }

        double line_values[4];
        status = nav_parse_line_values(record[2], 4, line_values);
        if (status != UTILS_ERROR_OK)
        {
            fclose(fp);
            return status;
        }
        eph->eccentricity = line_values[1];
        eph->sqrt_a = line_values[3];

        status = nav_parse_line_values(record[3], 4, line_values);
        if (status != UTILS_ERROR_OK)
        {
            fclose(fp);
            return status;
        }
        eph->toe_seconds = line_values[0];

        status = nav_parse_line_values(record[4], 4, line_values);
        if (status != UTILS_ERROR_OK)
        {
            fclose(fp);
            return status;
        }
        eph->inclination = line_values[0];
        eph->prn = prn;

        ++store->count;
    }

    fclose(fp);
    return (store->count > 0U) ? UTILS_ERROR_OK : UTILS_ERROR_NOT_FOUND;
}

utils_error_t nav_propagate_satellite(const nav_ephemeris_store_t* store, int prn,
                                      const utils_time_point_t* target_time,
                                      nav_satellite_state_t* state)
{
    if (store == NULL || target_time == NULL || state == NULL)
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }
    if (store->entries == NULL || store->count == 0)
    {
        nav_zero_state(state);
        return UTILS_ERROR_NOT_FOUND;
    }

    const nav_ephemeris_t* match = NULL;
    for (size_t i = 0; i < store->count; ++i)
    {
        if (store->entries[i].prn == prn)
        {
            match = &store->entries[i];
            break;
        }
    }

    if (match == NULL)
    {
        nav_zero_state(state);
        return UTILS_ERROR_NOT_FOUND;
    }

    nav_zero_state(state);
    state->prn = prn;
    state->epoch = *target_time;
    (void)match;
    return UTILS_ERROR_NOT_IMPLEMENTED;
}
