#include "nav.h"
#include <stdio.h>

int main(void)
{
    nav_ephemeris_t buffer[8];
    nav_ephemeris_store_t store;
    utils_time_point_t epoch = {2023, 1, 1, 0, 0, 10.0};
    nav_satellite_state_t state;

    if (nav_ephemeris_store_init(&store, buffer, 8) != UTILS_ERROR_OK) return 1;
    if (nav_load_broadcast_ephemeris("tests/fixtures/sample_nav.rnx", &store) != UTILS_ERROR_OK) return 2;

    for (size_t i = 0; i < store.count; ++i)
    {
        int prn = store.entries[i].prn;
        if (nav_propagate_satellite(&store, prn, &epoch, &state) == UTILS_ERROR_OK)
        {
            printf("PRN %d pos = (%.12f, %.12f, %.12f)\n", prn,
                   state.position_ecef[0], state.position_ecef[1], state.position_ecef[2]);
        }
    }
    return 0;
}
