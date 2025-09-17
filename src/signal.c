#include "signal.h"

#include <math.h>

#define SIGNAL_BASE_POWER_DBM (-130.0)
#define SIGNAL_DEFAULT_CN0_DBHZ (45.0)
#define SIGNAL_ADJUST_SLOPE_DB_PER_DBHZ (0.25)
#define SIGNAL_QUALITY_GOOD_THRESHOLD_DBM (-125.0)
#define SIGNAL_QUALITY_FAIR_THRESHOLD_DBM (-140.0)

signal_quality_t signal_classify_quality(double rx_power_dbm)
{
    if (!isfinite(rx_power_dbm))
    {
        return SIGNAL_QUALITY_POOR;
    }
    if (rx_power_dbm >= SIGNAL_QUALITY_GOOD_THRESHOLD_DBM)
    {
        return SIGNAL_QUALITY_GOOD;
    }
    if (rx_power_dbm >= SIGNAL_QUALITY_FAIR_THRESHOLD_DBM)
    {
        return SIGNAL_QUALITY_FAIR;
    }
    return SIGNAL_QUALITY_POOR;
}

utils_error_t signal_estimate_power(double cn0_db_hz, double losses_db,
                                    signal_power_result_t* output)
{
    if (output == NULL || !isfinite(cn0_db_hz) || !isfinite(losses_db))
    {
        return UTILS_ERROR_INVALID_ARGUMENT;
    }

    double cn0_adjust = (cn0_db_hz - SIGNAL_DEFAULT_CN0_DBHZ) * SIGNAL_ADJUST_SLOPE_DB_PER_DBHZ;
    double rx_power = SIGNAL_BASE_POWER_DBM + cn0_adjust - losses_db;

    output->rx_power_dbm = rx_power;
    output->quality = signal_classify_quality(rx_power);

    return UTILS_ERROR_OK;
}
