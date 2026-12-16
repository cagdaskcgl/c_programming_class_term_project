#include "control.h"

/* Returns 1 if value >= limit, using the tolerance from the general rules. */
static int reaches_limit(double value, double limit)
{
    return value >= limit - DECIMAL_TOLERANCE;
}

/* R5: choose the class from the unrounded OEE (highest limit first) */
static OeeClass choose_class(double oee_pct)
{
    if (reaches_limit(oee_pct, WORLD_CLASS_LIMIT))
        return CLASS_WORLD_CLASS;
    if (reaches_limit(oee_pct, FAIR_LIMIT))
        return CLASS_FAIR;
    return CLASS_POOR;
}

/*
 * R6: choose the energy flag.
 * good_units is checked first: Module 2 stores 0 kWh/unit when there are
 * no good units, so the energy value alone would wrongly give OK.
 */
static EnergyFlag choose_energy_flag(int good_units, double kWh_per_unit)
{
    if (good_units == 0)
        return ENERGY_NO_OUTPUT;
    if (reaches_limit(kWh_per_unit, HIGH_ENERGY_LIMIT))
        return ENERGY_HIGH;
    return ENERGY_OK;
}

void control_records(Record records[], int count)
{
    for (int i = 0; i < count; i++) {
        Record *r = &records[i];

        r->oee_class   = choose_class(r->oee_pct);
        r->energy_flag = choose_energy_flag(r->good_units, r->kWh_per_unit);
    }
}

const char *class_name(OeeClass oee_class)
{
    switch (oee_class) {
    case CLASS_WORLD_CLASS: return "WORLD_CLASS";
    case CLASS_FAIR:        return "FAIR";
    case CLASS_POOR:        return "POOR";
    }
    return "UNKNOWN";
}

const char *energy_name(EnergyFlag energy_flag)
{
    switch (energy_flag) {
    case ENERGY_OK:        return "OK";
    case ENERGY_HIGH:      return "HIGH";
    case ENERGY_NO_OUTPUT: return "NO_OUTPUT";
    }
    return "UNKNOWN";
}
