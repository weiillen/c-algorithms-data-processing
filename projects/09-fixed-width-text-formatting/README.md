# Fixed-Width Text Formatter

Formats a document into a pseudo-legal fixed-width layout with centered title lines, paragraph-aware wrapping, and periodic line numbering.

## What this demonstrates

- text parsing
- word wrapping
- file redirection
- global formatting state
- modular functions

## Build

```bash
gcc src/lab09.c -o fixed-width-formatter
```

## Run

```bash
./fixed-width-formatter 76 < data/US2981877.tex
```

## Repository contents

- `src/` - primary source file preserved byte-for-byte from the upload
- `data/` - original sample input files used by the program
- `development/` - earlier or alternative source versions, also preserved unchanged

## Notes

The preserved implementation accepts a total output width from 68 to 80 characters. Earlier source variants are retained under `development/`.

## Provenance and preservation

This implementation originated in an academic C programming sequence. The source code in this folder has not been refactored, corrected, reformatted, or rewritten for the portfolio. See the repository-level `ORIGINAL_FILE_MANIFEST.tsv` for its SHA-256 checksum and original archive path.
