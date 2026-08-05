# Structured Grade Report Analysis

Reads structured student records, computes weighted totals and category averages, and reports the top performers for each assessment.

## What this demonstrates

- structures and enums
- function pointers
- record parsing
- selection without full sorting
- aggregate statistics

## Build

```bash
gcc src/lab10_simp.c -o grade-report
```

## Run

```bash
./grade-report < data/lab10.dat
```

## Repository contents

- `src/` - primary source file preserved byte-for-byte from the upload
- `data/` - original sample input files used by the program
- `development/` - earlier or alternative source versions, also preserved unchanged

## Notes

The submitted-report source corresponds to the `lab10_simp.c` implementation. The separately uploaded alternative is retained under `development/` without modification.

## Provenance and preservation

This implementation originated in an academic C programming sequence. The source code in this folder has not been refactored, corrected, reformatted, or rewritten for the portfolio. See the repository-level `ORIGINAL_FILE_MANIFEST.tsv` for its SHA-256 checksum and original archive path.
