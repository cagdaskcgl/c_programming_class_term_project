#ifndef REPORT_H
#define REPORT_H

#include "common.h"

/* Writes the hourly production report and whole-file summary to output file.
 * Returns 1 on success and 0 if arguments or output file are invalid.
 */
int write_report(const char *filename, const Record records[], int count);

#endif /* REPORT_H */
