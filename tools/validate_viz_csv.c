#include "viz.h"

#include <stdio.h>

int main(int argc, char** argv)
{
    if (argc < 2)
    {
        fprintf(stderr, "Usage: %s <viz.csv>\n", argv[0]);
        return 2;
    }

    utils_error_t rc = viz_csv_validate_file(argv[1]);
    if (rc == UTILS_ERROR_OK)
    {
        printf("OK\n");
        return 0;
    }
    fprintf(stderr, "Invalid CSV (code=%d)\n", (int)rc);
    return 1;
}

