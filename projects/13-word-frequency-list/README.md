# Linked-List Word Frequency Counter

Tokenizes text, normalizes words to lowercase, and maintains a lexicographically ordered linked list of unique words and occurrence counts.

## What this demonstrates

- tokenization
- linked-list insertion
- dynamic strings
- lexicographic ordering
- case normalization

## Build

```bash
gcc src/lab13.c -o word-frequency
```

## Run

```bash
./word-frequency < data/nursery1.txt
```

## Repository contents

- `src/` - primary source file preserved byte-for-byte from the upload
- `data/` - original sample input files used by the program
- `development/` - earlier or alternative source versions, also preserved unchanged

## Notes

Internal apostrophes and hyphens are retained when surrounded by alphanumeric characters. Development variants are preserved under `development/`.

## Provenance and preservation

This implementation originated in an academic C programming sequence. The source code in this folder has not been refactored, corrected, reformatted, or rewritten for the portfolio. See the repository-level `ORIGINAL_FILE_MANIFEST.tsv` for its SHA-256 checksum and original archive path.
