Production Line OEE and Energy Monitor
Group 7: Güngör Efe Özkaya (CENG), Emirkan Kenar (IE), Çağdaş Kocaoğlu (EEE), Emrecan Güncü (EEE)

The program reads hourly production data from a CSV file, calculates OEE
and energy per good unit, labels each hour and writes a text report.

Build:
make clean
make

Run:
./production_monitor input.csv output.txt

Example:
./production_monitor tests/sample_input.csv output.txt

Files:
common.h: shared constants, enums and the Record struct
input.c, input.h: Module 1, read and check the CSV file (R1, R2)
analysis.c, analysis.h: Module 2, OEE and energy calculations (R3, R4, R6)
control.c, control.h: Module 3, OEE class and energy flag (R5, R6)
report.c, report.h: Module 4, output file and SUMMARY (R7, R8)
main.c: calls the modules in order
Makefile: builds the program
tests/: sample_input.csv and our test files
docs/: test plans, verification matrix, defect log, contribution record
eval/: the evaluation input file and our output

Test files:
sample_input.csv: file from the instructor. Expected: same output as section 9
perfect_hours.csv: no downtime, 120 good units. Expected: OEE 100.00, WORLD_CLASS
class_limits.csv: class limits. Expected: hour 0 OEE 85.00, hour 1 OEE 60.00
zero_output.csv: hours with no good units. Expected: hours 0 and 1 NO_OUTPUT
control_limits.csv: values on and near the limits of R5 and R6
m2_hand_calc.csv: hours with known hand calculations
single_record.csv: only one record. Expected: accepted, OEE 83.33
blank_lines_end.csv: empty lines at the end. Expected: accepted, 24 records
invalid_records.csv: good_units > total_units. Expected: error at line 3
nan_downtime.csv: downtime is "nan". Expected: error at line 5
hour_order_bad.csv: the same hour twice. Expected: error at line 4
hour_range_bad.csv: hour 24. Expected: error at line 3
downtime_bad.csv: downtime 75. Expected: error at line 3
negative_values_bad.csv: energy -0.1. Expected: error at line 3
performance_bad.csv: 101 units in 50 minutes. Expected: error at line 3
missing_field_bad.csv: only 4 fields. Expected: error at line 3
equal_oee.csv: hours 0 and 2 have equal OEE. Expected: best hour 0

Errors:
Invalid record: prints "ERROR: invalid record at line N" to stderr, exit code 1,
no report is written. The header is line 1.

Tested on: Windows (MSYS2 UCRT64, gcc) and Linux (gcc)
