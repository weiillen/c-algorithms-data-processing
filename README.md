# C Algorithms and Data Processing

A curated portfolio of original C implementations covering algorithmic enumeration, numerical methods, structured data processing, text formatting, linked lists, file I/O, and basic image processing.

The repository is organized to show progression from foundational control-flow exercises to larger programs that use modular functions, dynamic memory, data structures, and binary files.

> **Source preservation:** every included `.c` file is a byte-for-byte copy of the uploaded file. No source code was fixed, refactored, reformatted, renamed internally, or silently improved. SHA-256 checksums are recorded in [`ORIGINAL_FILE_MANIFEST.tsv`](ORIGINAL_FILE_MANIFEST.tsv).

## Featured implementations

| Project | Focus | Main concepts |
|---|---|---|
| [Lexicographic Permutation Generator](projects/05-lexicographic-permutations/) | Generates all permutations of seven letters in lexicographic order using the Pandita next-permutation procedure. | permutation generation, in-place swapping, suffix reversal |
| [Matrix Determinant via Leibniz Formula](projects/07-matrix-determinant/) | Computes square-matrix determinants by enumerating column permutations, tracking permutation parity, and applying the Leibniz formula. | permutation parity, Leibniz determinant formula, compile-time configuration |
| [Prime Factorization, GCD, and LCM with Arrays](projects/08-prime-factorization-arrays/) | Represents prime factors and exponents in parallel arrays, then derives the GCD and LCM of two positive integers. | prime factorization, parallel arrays, merge-style comparison |
| [Fixed-Width Text Formatter](projects/09-fixed-width-text-formatting/) | Formats a document into a pseudo-legal fixed-width layout with centered title lines, paragraph-aware wrapping, and periodic line numbering. | text parsing, word wrapping, file redirection |
| [Structured Grade Report Analysis](projects/10-grade-report-analysis/) | Reads structured student records, computes weighted totals and category averages, and reports the top performers for each assessment. | structures and enums, function pointers, record parsing |
| [Prime Factorization, GCD, and LCM with Linked Lists](projects/11-prime-factorization-linked-lists/) | Reimplements prime factorization, GCD, and LCM using dynamically allocated linked-list nodes instead of fixed arrays. | linked lists, dynamic memory allocation, ordered-list merging |
| [P6 PPM Image Processing](projects/12-ppm-image-processing/) | Reads binary P6 PPM images, converts RGB pixels to grayscale luminance, and reduces per-channel colour depth. | binary file I/O, two-dimensional dynamic allocation, pixel-wise transforms |
| [Linked-List Word Frequency Counter](projects/13-word-frequency-list/) | Tokenizes text, normalizes words to lowercase, and maintains a lexicographically ordered linked list of unique words and occurrence counts. | tokenization, linked-list insertion, dynamic strings |

## Foundational implementations

| Project | Focus | Main concepts |
|---|---|---|
| [Integer Unit Conversion](projects/01-unit-conversion/) | Converts an integer speed from kilometres per hour to miles per hour using arithmetic conversion and integer rounding. | integer arithmetic, formatted input/output, unit conversion |
| [Digit Grouping Formatter](projects/02-digit-grouping/) | Formats a ten-digit positive integer with comma-separated groups using division, modulo, and fixed-width numeric formatting. | integer decomposition, division and modulo, formatted output |
| [Roman Numeral Encoder](projects/03-roman-numerals/) | Encodes decimal integers from 1 to 3000 as Roman numerals by decomposing the input into thousands, hundreds, tens, and ones. | branching with switch statements, place-value decomposition, symbolic encoding |
| [Pythagorean Triple Enumerator](projects/04-pythagorean-triples/) | Enumerates integer triples satisfying a² + b² = c² under a fixed upper bound. | nested-loop search, square-root verification, algorithmic enumeration |

## Experimental implementation

| Project | Focus | Main concepts |
|---|---|---|
| [Blackjack Probability Simulation](projects/06-blackjack-probability-simulation/) | Runs repeated random card draws to estimate the probability and average card count for reaching target totals from 4 through 21. | Monte Carlo simulation, pseudo-random sampling, state handling for aces |

The Blackjack simulation is included for completeness and development history, but its original evaluation identified incorrect output. It is therefore not presented as a validated numerical result.

## Technical progression

1. **Scalar computation and formatting** - unit conversion, digit grouping, and Roman-numeral encoding.
2. **Enumeration and simulation** - Pythagorean triples, lexicographic permutations, and randomized card draws.
3. **Algorithmic mathematics** - matrix determinants through permutations, prime factorization, GCD, and LCM.
4. **Structured data processing** - record parsing, weighted statistics, top-score selection, and formatted reports.
5. **Text and memory structures** - word wrapping, tokenization, dynamically allocated strings, and linked lists.
6. **Binary data handling** - P6 PPM parsing, grayscale luminance conversion, and colour-depth reduction.

## Repository structure

```text
.
├── README.md
├── ORIGINAL_FILE_MANIFEST.tsv
├── docs/
│   ├── BUILD_CHECK.md
│   └── CURATION.md
└── projects/
    ├── 01-unit-conversion/
    ├── ...
    └── 13-word-frequency-list/
```

Each project contains its own README and an unchanged primary source file under `src/`. Original sample inputs are retained where they are needed for reproducibility. Earlier source variants are separated into `development/` rather than mixed with the main implementation.

## Building the programs

Each project README contains the exact compile and run commands for that implementation. The primary source files were checked with GCC 14.2.0 in C11 mode. All thirteen primary sources compiled successfully; detailed results and warning notes are in [`docs/BUILD_CHECK.md`](docs/BUILD_CHECK.md).

## Portfolio framing

These programs were developed during an introductory programming sequence and are presented as a progression portfolio rather than as independent research. The value of the collection is in the increasing implementation complexity: from arithmetic and control flow to permutation algorithms, structured records, linked lists, dynamic allocation, file parsing, and pixel-level processing.

## Privacy note

The original academic headers, including the student identifier and name embedded in the source comments, remain unchanged to preserve source integrity. Review them before publishing the repository publicly.

## License

No open-source license is granted by this repository. The code is provided as a personal academic portfolio.
