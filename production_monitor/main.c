#include <stdio.h>
#include "common.h"
#include "input.h"
#include "analysis.h"
#include "control.h"
#include "report.h"
int main(int argc, char *argv[]) {
    static Record records[MAX_RECORDS];
    int count = 0;
    if (argc != 3) { fprintf(stderr, "Usage: %s input.csv output.txt\n", argv[0]); return 1; }
    if (!read_records(argv[1], records, &count)) return 1;
    analyse_records(records, count);
    control_records(records, count);
    if (!write_report(argv[2], records, count)) return 1;
    return 0;
}
