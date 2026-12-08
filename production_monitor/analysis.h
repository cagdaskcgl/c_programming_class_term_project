#ifndef ANALYSIS_H
#define ANALYSIS_H

#include "common.h"

/*
 * Module 2 interface.
 * Fills the calculated fields of every record (R3, R4, R6):
 * run_time_min, availability, performance, quality, oee_pct, kWh_per_unit.
 * The records must already be validated by Module 1 (read_records).
 */
void analyse_records(Record records[], int count);

#endif /* ANALYSIS_H */
