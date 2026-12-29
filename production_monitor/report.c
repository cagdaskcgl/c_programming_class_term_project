#include <stdio.h>
#include "report.h"
#include "control.h"

/* Module 4 - Monitoring and Output (R7, R8). */
int write_report(const char *filename, const Record records[], int count)
{
    FILE *fp;
    long long total_units = 0;
    long long good_units = 0;
    double total_energy = 0.0;
    double oee_sum = 0.0;
    double energy_per_good_unit;
    double average_oee;
    int best_index = 0;
    int worst_index = 0;
    int world_class_count = 0;
    int fair_count = 0;
    int poor_count = 0;
    int high_energy_count = 0;
    int no_output_count = 0;
    int i;

    if (filename == NULL || records == NULL || count <= 0 || count > MAX_RECORDS) {
        fprintf(stderr, "ERROR: invalid arguments to write_report.\n");
        return 0;
    }

    fp = fopen(filename, "w");
    if (fp == NULL) {
        fprintf(stderr, "ERROR: cannot open output file '%s'.\n", filename);
        return 0;
    }

    /* Collect whole-file totals and status counts without changing records. */
    for (i = 0; i < count; ++i) {
        total_units += records[i].total_units;
        good_units += records[i].good_units;
        total_energy += records[i].energy_kWh;
        oee_sum += records[i].oee_pct;

        if (records[i].oee_pct > records[best_index].oee_pct)
            best_index = i;
        if (records[i].oee_pct < records[worst_index].oee_pct)
            worst_index = i;

        switch (records[i].oee_class) {
        case CLASS_WORLD_CLASS: ++world_class_count; break;
        case CLASS_FAIR:        ++fair_count; break;
        case CLASS_POOR:        ++poor_count; break;
        }

        switch (records[i].energy_flag) {
        case ENERGY_HIGH:      ++high_energy_count; break;
        case ENERGY_NO_OUTPUT: ++no_output_count; break;
        case ENERGY_OK:        break;
        }
    }

    /* R7: whole-file energy per good unit; 0 if there are no good units. */
    energy_per_good_unit = (good_units == 0) ? 0.0 : total_energy / (double)good_units;
    average_oee = oee_sum / (double)count;

    fprintf(fp, "PRODUCTION LINE OEE AND ENERGY REPORT\n");
    fprintf(fp, "Planned time: 60 min per hour, ideal cycle time: 30 s\n");
    fprintf(fp, "Hour,Avail_pct,Perf_pct,Quality_pct,OEE_pct,kWh_per_unit,Class,Energy\n");

    /* One line per hour. Convert A, P and Q ratios to percentages for output. */
    for (i = 0; i < count; ++i) {
        fprintf(fp, "%d,%.2f,%.2f,%.2f,%.2f,%.2f,%s,%s\n",
                records[i].hour,
                records[i].availability * 100.0,
                records[i].performance * 100.0,
                records[i].quality * 100.0,
                records[i].oee_pct,
                records[i].kWh_per_unit,
                class_name(records[i].oee_class),
                energy_name(records[i].energy_flag));
    }

    fprintf(fp, "SUMMARY\n");
    fprintf(fp, "Total units: %lld, good units: %lld\n", total_units, good_units);
    fprintf(fp, "Total energy: %.2f kWh\n", total_energy);
    fprintf(fp, "Energy per good unit: %.2f kWh\n", energy_per_good_unit);
    fprintf(fp, "Average OEE: %.2f %%\n", average_oee);
    fprintf(fp, "Best hour: %d (OEE %.2f %%)\n",
            records[best_index].hour, records[best_index].oee_pct);
    fprintf(fp, "Worst hour: %d (OEE %.2f %%)\n",
            records[worst_index].hour, records[worst_index].oee_pct);
    fprintf(fp, "Class counts: WORLD_CLASS=%d, FAIR=%d, POOR=%d\n",
            world_class_count, fair_count, poor_count);
    fprintf(fp, "High energy hours: %d, no output hours: %d\n",
            high_energy_count, no_output_count);

    if (fclose(fp) != 0) {
        fprintf(stderr, "ERROR: failed to finish writing output file '%s'.\n", filename);
        return 0;
    }
    return 1;
}
