# Module 1 — Test Plan

Record each test's purpose and expected result before running it. The original `sample_input.csv` is a public starting test and must remain unchanged.

| Test | Input / condition | Expected result |
|---|---|---|
| Original sample | 24 valid hourly records | All records accepted |
| Perfect production | 24 hours, no downtime, 120 total and good units each hour | Accepted; downstream calculation should produce OEE 100.00% |
| OEE class limits | Hour 0 has 102/120 good units; hour 1 has 72/120; no downtime | Accepted; downstream OEE values should be exactly 85.00% and 60.00% |
| Zero output | One hour has 60 min downtime and zero units; another has zero good units | Accepted when other fields satisfy validation |
| Invalid good count | `good_units > total_units` | Reject; required error line uses the physical line number |
| Hour lower/upper boundaries | Hours 0 and 23 | Accepted when records are in increasing order |
| Hour order violation | Duplicate or decreasing hour | Reject the offending record |
| Downtime boundaries | 0 and 60 | Accepted if the performance rule is also satisfied |
| Downtime out of range | Below 0 or above 60 | Reject |
| Negative values | Negative unit count or energy | Reject |
| Performance boundary | `total_units * 0.5 == 60 - downtime_min` | Accepted |
| Performance above 100% | `total_units * 0.5 > 60 - downtime_min` | Reject |
| Missing file | Input path does not exist | Print file error and exit non-zero |
| Capacity | Maximum supported array capacity | Must not write outside the records array |

## Team-created CSV files

The four required additional test files are in the repository:

- `perfect_hours.csv`
- `class_limits.csv`
- `zero_output.csv`
- `invalid_records.csv`

## Results log

For every test, record the test file, purpose, expected result, actual result, PASS/FAIL, and defect ID (if any). Do not mark a test PASS until it has actually 
| Test File | Purpose | Expected Result | Actual Result | PASS/FAIL | Defect ID |
|---|---|---|---|---|---|
| perfect_hours.csv | Test perfect production | 24 records accepted; OEE 100.00% | 24 records accepted; OEE not yet calculated | PARTIAL | - |
| class_limits.csv | Test OEE class limits | OEE values of 85.00% and 60.00% | 24 records accepted; OEE limits not yet verified | PARTIAL | - |
| zero_output.csv | Test zero production and zero good units | All 24 records accepted | 24 records accepted successfully | PASS | - |
| invalid_records.csv | Test good units exceeding total units | Reject at line 3 | Rejected at line 3 with expected error | PASS | - |
