#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include "input.h"

#define LINE_BUF_SIZE 256   /* max length of one CSV line */

/* Returns 1 if the line has only whitespace, otherwise 0. */
static int is_blank_line(const char *line) {
    for (int i = 0; line[i] != '\0'; i++) {
        if (!isspace((unsigned char)line[i])) {
            return 0;
        }
    }
    return 1;
}

/* Removes trailing spaces, '\n' and '\r' (Windows line endings). */
static void trim_trailing_whitespace(char *line) {
    size_t len = strlen(line);
    while (len > 0 && isspace((unsigned char)line[len - 1])) {
        line[--len] = '\0';
    }
}

/* Reads a whole number and moves *p after it. Returns 0 if it is not valid. */
static int parse_int(const char **p, int *out) {
    char *end;
    errno = 0;
    long v = strtol(*p, &end, 10);
    if (end == *p || errno == ERANGE || v < INT_MIN || v > INT_MAX) {
        return 0;
    }
    *out = (int)v;
    *p = end;
    return 1;
}

/* Reads a decimal number and moves *p after it. Rejects nan and inf. */
static int parse_double(const char **p, double *out) {
    char *end;
    double v = strtod(*p, &end);
    if (end == *p || !isfinite(v)) {
        return 0;
    }
    *out = v;
    *p = end;
    return 1;
}

/* Skips spaces and one comma. Returns 0 if there is no comma. */
static int skip_comma(const char **p) {
    while (isspace((unsigned char)**p)) {
        (*p)++;
    }
    if (**p != ',') {
        return 0;
    }
    (*p)++;
    return 1;
}

/* Reads exactly 5 fields. Returns 0 for missing, extra or non-numeric fields. */
static int parse_line(const char *line, Record *rec) {
    const char *p = line;
    return parse_int(&p, &rec->hour) && skip_comma(&p) &&
           parse_double(&p, &rec->downtime_min) && skip_comma(&p) &&
           parse_int(&p, &rec->total_units) && skip_comma(&p) &&
           parse_int(&p, &rec->good_units) && skip_comma(&p) &&
           parse_double(&p, &rec->energy_kWh) && *p == '\0';
}

/*
 * Module 1: reads the CSV file, validates every record (R1, R2)
 * and stores valid records in the records array.
 * Returns 1 on success, 0 on the first error.
 */
int read_records(const char *filename, Record records[], int *count) {
    if (filename == NULL || records == NULL || count == NULL) {
        fprintf(stderr, "ERROR: invalid arguments to read_records.\n");
        return 0;
    }

    /* File cannot be opened -> error message, non-zero exit in main */
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "ERROR: cannot open input file '%s'.\n", filename);
        return 0;
    }

    *count = 0;
    char line[LINE_BUF_SIZE];
    int line_num = 0;       /* physical line number in the file */
    int prev_hour = -1;     /* used to check that hour increases */
    int blank_line_num = 0; /* first blank line, 0 if there is none */

    /* Line 1 must be the header line */
    if (fgets(line, sizeof(line), fp) == NULL) {
        fprintf(stderr, "ERROR: invalid record at line 1\n");
        fclose(fp);
        return 0;
    }
    line_num = 1;

    /* Read data lines one by one (first data line is line 2) */
    while (fgets(line, sizeof(line), fp) != NULL) {
        line_num++;
        trim_trailing_whitespace(line);

        /* Blank lines are allowed only at the end of the file */
        if (is_blank_line(line)) {
            if (blank_line_num == 0) {
                blank_line_num = line_num;
            }
            continue;
        }
        if (blank_line_num != 0) {
            fprintf(stderr, "ERROR: invalid record at line %d\n", blank_line_num);
            fclose(fp);
            return 0;
        }

        /* R1: the array can hold at most MAX_RECORDS records */
        if (*count >= MAX_RECORDS) {
            fprintf(stderr, "ERROR: invalid record at line %d\n", line_num);
            fclose(fp);
            return 0;
        }

        /* Missing field, extra field or non-numeric value */
        Record rec = {0};
        if (!parse_line(line, &rec)) {
            fprintf(stderr, "ERROR: invalid record at line %d\n", line_num);
            fclose(fp);
            return 0;
        }

        /* R2: hour must be 0..23 and increasing */
        if (rec.hour < 0 || rec.hour > 23 || rec.hour <= prev_hour) {
            fprintf(stderr, "ERROR: invalid record at line %d\n", line_num);
            fclose(fp);
            return 0;
        }

        /* R2: downtime must be 0..60 minutes */
        if (rec.downtime_min < 0.0 ||
            rec.downtime_min > PLANNED_MINUTES_PER_HOUR) {
            fprintf(stderr, "ERROR: invalid record at line %d\n", line_num);
            fclose(fp);
            return 0;
        }

        /* R2: units not negative, good_units not more than total_units */
        if (rec.total_units < 0 || rec.good_units < 0 || rec.good_units > rec.total_units) {
            fprintf(stderr, "ERROR: invalid record at line %d\n", line_num);
            fclose(fp);
            return 0;
        }

        /* R2: energy not negative */
        if (rec.energy_kWh < 0.0) {
            fprintf(stderr, "ERROR: invalid record at line %d\n", line_num);
            fclose(fp);
            return 0;
        }

        /* R2: total_units x 0.5 min must fit in run time (max 100 % performance) */
        double run_time = PLANNED_MINUTES_PER_HOUR - rec.downtime_min;
        double required_time = (double)rec.total_units * IDEAL_CYCLE_MINUTES;
        if (required_time > run_time + DECIMAL_TOLERANCE) {
            fprintf(stderr, "ERROR: invalid record at line %d\n", line_num);
            fclose(fp);
            return 0;
        }

        /* Record is valid: store it */
        records[*count] = rec;
        (*count)++;
        prev_hour = rec.hour;
    }

    fclose(fp);

    /* A file with no data records cannot give a report */
    if (*count == 0) {
        fprintf(stderr, "ERROR: invalid record at line 2\n");
        return 0;
    }

    return 1;
}
