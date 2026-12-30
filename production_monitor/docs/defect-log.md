# Defect Log

| No | Date | Problem | File | Fix | Found by | Status |
|---|---|---|---|---|---|---|
| 1 | Week 10 | Code was in one repository, tests and documents were in another one | repository | Move the test files and the test plan to one main repository | Güngör | Closed |
| 2 | Week 10 | An old program ran instead of the new build, so no OEE values were shown | production_monitor.exe | Delete the .exe and run make clean before make | Güngör | Closed |
| 3 | Week 10 | Two Module 1 tests stayed PARTIAL because OEE was not calculated yet | main.c, analysis.c | Connect Module 2 and run both tests again: 100.00, 85.00 and 60.00 | Emirkan | Closed |
| 4 | Week 10 | "nan" and "inf" were accepted as numbers | input.c | Check numbers with isfinite() in parse_double() | Emrecan | Closed |
| 5 | Week 13 | main.c printed a temporary table on the screen and did not write the output file | main.c | Remove the table and call write_report() | Emrecan | Closed |
| 6 | Week 13 | report.c was not in the Makefile, so the full program could not be built | Makefile | Add report.c and report.h | Emrecan | Closed |
| 7 | Week 14 | Files with fewer than 24 records were rejected. The Week 12 example accepts one record | input.c, common.h | Remove MIN_RECORDS, reject only a file with no records | Güngör (AI-assisted check) | Closed |
| 8 | Week 14 | An empty line was printed before SUMMARY. Section 9 has no empty line there | report.c | Remove the extra newline | Güngör (AI-assisted check) | Closed |
| 9 | Week 14 | Very large unit counts could overflow and become a wrong number | input.c | Read whole numbers with strtol() and check the range | Güngör (AI-assisted check) | Closed |

Open question: R1 asks for up to 500 records, but R2 allows only hours 0 to 23 in
increasing order, so a valid file can have at most 24 records.
