#include "analysis.h"

/* R3: run time = planned time - downtime (min) */
static double calc_run_time(double downtime_min)
{
    return PLANNED_MINUTES_PER_HOUR - downtime_min;
}

/* R4: availability = run time / 60 */
static double calc_availability(double run_time_min)
{
    return run_time_min / PLANNED_MINUTES_PER_HOUR;
}

/* R4: performance = total_units x 0.5 / run time (0 if run time is 0) */
static double calc_performance(int total_units, double run_time_min)
{
    if (run_time_min <= DECIMAL_TOLERANCE)
        return 0.0;
    return total_units * IDEAL_CYCLE_MINUTES / run_time_min;
}

/* R4: quality = good_units / total_units (0 if total_units is 0) */
static double calc_quality(int good_units, int total_units)
{
    if (total_units == 0)
        return 0.0;
    return (double)good_units / total_units;
}

/* R6: energy per good unit = energy_kWh / good_units (0 if no good units) */
static double calc_kWh_per_unit(double energy_kWh, int good_units)
{
    if (good_units == 0)
        return 0.0;
    return energy_kWh / good_units;
}

void analyse_records(Record records[], int count)
{
    for (int i = 0; i < count; i++) {
        Record *r = &records[i];

        r->run_time_min = calc_run_time(r->downtime_min);
        r->availability = calc_availability(r->run_time_min);
        r->performance  = calc_performance(r->total_units, r->run_time_min);
        r->quality      = calc_quality(r->good_units, r->total_units);
        /* R4: OEE % = A x P x Q x 100 (no rounding here, only when printing) */
        r->oee_pct      = r->availability * r->performance * r->quality * 100.0;
        r->kWh_per_unit = calc_kWh_per_unit(r->energy_kWh, r->good_units);
    }
}
