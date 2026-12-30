# Module 3 — Decision Rules and Test Plan

## Interface

`control_records()` runs after `analyse_records()`. It reads `oee_pct`, `good_units` and `kWh_per_unit`, and fills `oee_class` and `energy_flag` in every record. `class_name()` and `energy_name()` return the report text, so Module 4 can print it directly.

## Decision rules

| Rule | Order of checks | Result |
|---|---|---|
| R5 | OEE >= 85.00 - 0.0001 | WORLD_CLASS |
| R5 | otherwise, OEE >= 60.00 - 0.0001 | FAIR |
| R5 | otherwise | POOR |
| R6 | good_units is 0 | NO_OUTPUT |
| R6 | otherwise, energy per good unit >= 0.50 - 0.0001 | HIGH |
| R6 | otherwise | OK |

- Decisions use unrounded values. An hour can print 0.50 kWh/unit and still be OK (hour 5 below).
- NO_OUTPUT is checked first because Module 2 stores 0 kWh/unit when there are no good units.
- The tolerance is needed: an OEE of exactly 85 can be stored as 84.99999999999999 (hour 10 below).

## Boundary tests: `tests/control_limits.csv`

The purpose and expected results were fixed before the program was run.

| Hour | Record | Purpose | Expected class | Expected flag | Result |
|---|---|---|---|---|---|
| 0 | `0,0,120,102,50.9` | OEE exactly 85.00; 0.499 kWh/unit | WORLD_CLASS | OK | PASS |
| 1 | `1,0,120,101,30.0` | OEE 84.17, one good unit below 85 | FAIR | OK | PASS |
| 2 | `2,0,120,72,30.0` | OEE exactly 60.00 | FAIR | OK | PASS |
| 3 | `3,0,120,71,30.0` | OEE 59.17, one good unit below 60 | POOR | OK | PASS |
| 4 | `4,0,120,100,50.0` | Exactly 0.50 kWh/unit | FAIR | HIGH | PASS |
| 5 | `5,0,120,100,49.9` | 0.499 kWh/unit: prints 0.50 but is below the limit | FAIR | OK | PASS |
| 6 | `6,0,120,100,49.995` | 0.49995 kWh/unit: inside the 0.0001 tolerance | FAIR | HIGH | PASS |
| 7 | `7,0,120,100,50.1` | 0.501 kWh/unit, just above the limit | FAIR | HIGH | PASS |
| 8 | `8,60,0,0,3.0` | 60 min downtime, no units | POOR | NO_OUTPUT | PASS |
| 9 | `9,0,10,0,5.0` | Units produced but none good | POOR | NO_OUTPUT | PASS |
| 10 | `10,3,105,102,30.0` | OEE is 85, but stored as 84.99999999999999 | WORLD_CLASS | OK | PASS |
| 11 | `11,1,75,72,30.0` | OEE is 60, but stored as 59.999999999999986 | FAIR | OK | PASS |
| 12 | `12,0,120,1,0.0` | Zero energy with one good unit is not NO_OUTPUT | POOR | OK | PASS |
| 13-23 | `h,0,120,120,30.0` | Normal operation | WORLD_CLASS | OK | PASS |

## Other test files

| Test file | Expected result | Actual result | PASS/FAIL |
|---|---|---|---|
| sample_input.csv | WORLD_CLASS=14, FAIR=6, POOR=4; HIGH=1, NO_OUTPUT=1 (project document, section 9) | Same counts | PASS |
| class_limits.csv | Hour 0 WORLD_CLASS, hour 1 FAIR | Same | PASS |
| perfect_hours.csv | 24 hours WORLD_CLASS and OK | Same | PASS |
| zero_output.csv | Hours 0 and 1 POOR and NO_OUTPUT | Same | PASS |
| m2_hand_calc.csv | Hours 2 and 4 NO_OUTPUT; hour 5 HIGH (42.5 / 85 = 0.50) | Same | PASS |
| invalid_records.csv | Error at line 3, non-zero exit, no decisions | Same, exit code 1 | PASS |

## How to run

```
make
./production_monitor tests/control_limits.csv output.txt
```

The class and energy flag of each hour are the last two columns of the table in `output.txt`.
