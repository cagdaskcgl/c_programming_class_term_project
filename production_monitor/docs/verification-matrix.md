# Verification Matrix

| Req. | Test file | Expected result | Actual result | Pass? |
|---|---|---|---|---|
| R1 | sample_input.csv | 24 records read, 24 hourly lines | 24 hourly lines | Yes |
| R1 | single_record.csv | 1 record accepted, OEE 83.33 | Same | Yes |
| R2 | invalid_records.csv | Error at line 3, exit code 1, no report | Same | Yes |
| R2 | nan_downtime.csv | Error at line 5, exit code 1, no report | Same | Yes |
| R3 | m2_hand_calc.csv | Hour 4: downtime 30, run time 30 min, availability 50.00 | 50.00 | Yes |
| R4 | m2_hand_calc.csv | Hour 0: 100.00, 96.67, 96.55, OEE 93.33 | Same | Yes |
| R4 | perfect_hours.csv | OEE 100.00 for every hour | Same | Yes |
| R5 | class_limits.csv | OEE 85.00 WORLD_CLASS, OEE 60.00 FAIR | Same | Yes |
| R6 | control_limits.csv | Hour 4: 0.50 kWh is HIGH; hour 5: 0.499 kWh is OK | Same | Yes |
| R6 | zero_output.csv | Hours 0 and 1 NO_OUTPUT, 0.00 kWh | Same | Yes |
| R7 | sample_input.csv | Units 2396 / 2297, 683.00 kWh, average OEE 79.76, best hour 16, worst hour 12 | Same | Yes |
| R7 | perfect_hours.csv | All hours equal: best hour 0 and worst hour 0 | Same | Yes |
| R8 | sample_input.csv | WORLD_CLASS=14, FAIR=6, POOR=4, HIGH 1, no output 1 | Same | Yes |
