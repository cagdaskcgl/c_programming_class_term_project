#ifndef INPUT_H
#define INPUT_H

#include "common.h"

/*
 * Proposed Module 1 interface — confirm with the Module 1 leader/team
 * before the implementation is merged.
 *
 * filename: input CSV path
 * records: caller-owned array with capacity MAX_RECORDS
 * count: output parameter for the number of accepted records
 *
 * Proposed return convention:
 *   1 = success
 *   0 = failure (invalid input or file error)
 *
 * For an invalid record, the implementation must print exactly one
 * diagnostic to stderr in the required form and stop processing.
 */
int read_records(const char *filename, Record records[], int *count);

#endif /* INPUT_H */
