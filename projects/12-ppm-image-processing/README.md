# P6 PPM Image Processing

Reads binary P6 PPM images, converts RGB pixels to grayscale luminance, and reduces per-channel colour depth.

## What this demonstrates

- binary file I/O
- two-dimensional dynamic allocation
- pixel-wise transforms
- colour representation

## Build

```bash
gcc src/lab12.c -o ppm-image-processing
```

## Run

```bash
./ppm-image-processing input.ppm output.ppm 0
```

## Repository contents

- `src/` - primary source file preserved byte-for-byte from the upload

## Notes

A depth argument of `0` selects grayscale conversion; values from `1` to `8` select reduced colour depth. No sample PPM image was included in the upload.

## Provenance and preservation

This implementation originated in an academic C programming sequence. The source code in this folder has not been refactored, corrected, reformatted, or rewritten for the portfolio. See the repository-level `ORIGINAL_FILE_MANIFEST.tsv` for its SHA-256 checksum and original archive path.
