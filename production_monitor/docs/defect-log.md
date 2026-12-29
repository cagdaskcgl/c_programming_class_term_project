# Defect Log

| No | Date | Problem | File | Fix | Found by | Status |
|---|---|---|---|---|---|---|
| 1 | Week 10 | An old program ran instead of the new build, so no OEE values were shown | production_monitor.exe | Delete the .exe from the repository, run make clean before make | Gungor | Closed |
| 2 | Week 10 | "nan" and "inf" were accepted as numbers | input.c | Check numbers with isfinite() in parse_double() | Emrecan | Closed |
| 3 | Week 14 | Files with fewer than 24 records were rejected. The Week 12 example accepts one record | input.c, common.h | Remove MIN_RECORDS, reject only a file with no records | Gungor (AI-assisted check) | Closed |
| 4 | Week 14 | An empty line was printed before SUMMARY. Section 9 has no empty line there | report.c | Remove the extra newline | Gungor (AI-assisted check) | Closed |
| 5 | Week 14 | Very large unit counts could overflow and become a wrong number | input.c | Read whole numbers with strtol() and check the range | Gungor (AI-assisted check) | Closed |

Open question: R1 asks for up to 500 records, but R2 allows only hours 0 to 23 in
increasing order, so a valid file can have at most 24 records.
