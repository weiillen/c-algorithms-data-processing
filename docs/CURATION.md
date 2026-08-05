# Curation notes

This repository is a portfolio wrapper around the uploaded programming work.

## Included

- Every uploaded C source file, preserved byte-for-byte
- Primary implementations placed under each project's `src/` directory
- Earlier and alternative C source versions placed under `development/`
- Sample input files required to reproduce representative runs
- New documentation files written specifically for the portfolio
- A SHA-256 preservation manifest

## Excluded from the GitHub-ready package

- Assignment PDFs
- Automated grading reports
- Compiled executables such as `a.out`
- Vim swap files
- `.DS_Store`, `__MACOSX`, and other operating-system metadata
- Editor-specific configuration files
- Generated comparison and output text files
- Large tutorial PDFs unrelated to the portfolio presentation

These exclusions do not modify the source code. They remove submission-system artifacts, generated files, and unrelated materials that would distract from the implementations.

## Primary-file selection

Where several source versions were present, the file matching the submitted report or the clearly named final file is placed in `src/`. Other `.c` files remain available under `development/` unchanged.

For the grade-report project, the submitted report corresponds to the structure and function names in `lab10_simp.c`; the separately uploaded `lab10_gpt.c` is retained as an alternative under `development/`.
