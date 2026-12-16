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

/* Decision limits (Module 3) */
#define WORLD_CLASS_LIMIT 85.0   /* OEE %, R5 */
#define FAIR_LIMIT 60.0          /* OEE %, R5 */
#define HIGH_ENERGY_LIMIT 0.50   /* kWh per good unit, R6 */

/* R5: OEE class of an hour */
typedef enum {
    CLASS_WORLD_CLASS,
    CLASS_FAIR,
    CLASS_POOR
} OeeClass;

/* R6: energy flag of an hour */
typedef enum {
    ENERGY_OK,
    ENERGY_HIGH,
    ENERGY_NO_OUTPUT
} EnergyFlag;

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

    /* Decisions (filled by Module 3 - control.c) */
    OeeClass oee_class;
    EnergyFlag energy_flag;
} Record;

#endif /* COMMON_H */
