# Blackjack Probability Simulation

Runs repeated random card draws to estimate the probability and average card count for reaching target totals from 4 through 21.

## What this demonstrates

- Monte Carlo simulation
- pseudo-random sampling
- state handling for aces
- aggregation

## Build

```bash
gcc src/lab06.c -o blackjack-simulation
```

## Run

```bash
./blackjack-simulation
```

## Repository contents

- `src/` - primary source file preserved byte-for-byte from the upload

## Notes

This is preserved as an experimental implementation. The original evaluation reported incorrect output, so its numerical results should not be treated as validated.

## Provenance and preservation

This implementation originated in an academic C programming sequence. The source code in this folder has not been refactored, corrected, reformatted, or rewritten for the portfolio. See the repository-level `ORIGINAL_FILE_MANIFEST.tsv` for its SHA-256 checksum and original archive path.
