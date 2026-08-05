# Matrix Determinant via Leibniz Formula

Computes square-matrix determinants by enumerating column permutations, tracking permutation parity, and applying the Leibniz formula.

## What this demonstrates

- permutation parity
- Leibniz determinant formula
- compile-time configuration
- standard-input redirection

## Build

```bash
gcc -DN=3 src/lab07.c -o matrix-determinant
```

## Run

```bash
./matrix-determinant < data/mat3.in
```

## Repository contents

- `src/` - primary source file preserved byte-for-byte from the upload
- `data/` - original sample input files used by the program

## Notes

The matrix dimension is selected at compile time with `-DN=<size>`. Matching sample inputs are included from 3×3 through 20×20.

## Provenance and preservation

This implementation originated in an academic C programming sequence. The source code in this folder has not been refactored, corrected, reformatted, or rewritten for the portfolio. See the repository-level `ORIGINAL_FILE_MANIFEST.tsv` for its SHA-256 checksum and original archive path.
