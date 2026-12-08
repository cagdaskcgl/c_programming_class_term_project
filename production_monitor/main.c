#include <stdio.h>
#include "common.h"
#include "input.h"
#include "analysis.h"

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s input.csv output.txt\n", argv[0]);
        return 1;
    }

    static Record records[MAX_RECORDS];
    int count = 0;

    /* Module 1: read and validate */
    if (!read_records(argv[1], records, &count)) {
        return 1;
    }

    /* Module 2: calculations */
    analyse_records(records, count);

    /* Module 3 (control_records) and Module 4 (write_report) come here. */

    /* TEMPORARY until Module 4: print the calculated values */
    printf("Hour,Avail_pct,Perf_pct,Quality_pct,OEE_pct,kWh_per_unit\n");
    for (int i = 0; i < count; i++) {
        printf("%d,%.2f,%.2f,%.2f,%.2f,%.2f\n", records[i].hour,
               records[i].availability * 100.0, records[i].performance * 100.0,
               records[i].quality * 100.0, records[i].oee_pct,
               records[i].kWh_per_unit);
    }
    return 0;
}
