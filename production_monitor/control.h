#ifndef CONTROL_H
#define CONTROL_H

#include "common.h"

/*
 * Module 3 interface.
 * Fills oee_class (R5) and energy_flag (R6) of every record.
 * The records must already be calculated by Module 2 (analyse_records).
 */
void control_records(Record records[], int count);

/* Text used in the report: "WORLD_CLASS", "FAIR" or "POOR" */
const char *class_name(OeeClass oee_class);

/* Text used in the report: "OK", "HIGH" or "NO_OUTPUT" */
const char *energy_name(EnergyFlag energy_flag);

#endif /* CONTROL_H */
