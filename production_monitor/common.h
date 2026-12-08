#ifndef COMMON_H
#define COMMON_H

/*
 * Shared project definitions.
 * All module source files must include this header.
 */

#define MAX_RECORDS 500
#define MIN_RECORDS 24
#define PLANNED_MINUTES_PER_HOUR 60.0
#define IDEAL_CYCLE_MINUTES 0.5
#define DECIMAL_TOLERANCE 0.0001

/*
 * Raw hourly input data.
 * downtime_min is double because the specification gives a range but
 * does not explicitly restrict downtime values to whole minutes.
 */
typedef struct {
    int hour;
    double downtime_min;
    int total_units;
    int good_units;
    double energy_kWh;

    /* Calculated values (filled by Module 2 - analysis.c) */
    double run_time_min;
    double availability;     /* 0..1 */
    double performance;      /* 0..1 */
    double quality;          /* 0..1 */
    double oee_pct;          /* 0..100 */
    double kWh_per_unit;
} Record;

#endif /* COMMON_H */
