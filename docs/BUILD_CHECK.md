# Build check

Environment:

```text
gcc (Debian 14.2.0-19) 14.2.0
Compilation mode: -std=c11 -Wall -Wextra
```

All thirteen primary source files compiled successfully without source modification.

| Project | Result | Warning notes |
|---|---|---|
| 01 Unit Conversion | Passed | None |
| 02 Digit Grouping | Passed | None |
| 03 Roman Numerals | Passed | None |
| 04 Pythagorean Triples | Passed | None |
| 05 Lexicographic Permutations | Passed | None |
| 06 Blackjack Probability Simulation | Passed | None |
| 07 Matrix Determinant | Passed | Compiled with `-DN=3` |
| 08 Prime Factorization with Arrays | Passed | None |
| 09 Fixed-Width Text Formatting | Passed | None |
| 10 Grade Report Analysis | Passed | One unused local variable under `-Wall -Wextra` |
| 11 Prime Factorization with Linked Lists | Passed | Unused `argc` parameter |
| 12 PPM Image Processing | Passed | Unused `argc` parameter |
| 13 Word Frequency List | Passed | None |

Compilation success is not a claim that every algorithm or numerical result is fully validated. In particular, the original evaluation of the Blackjack simulation reported incorrect output; that implementation is documented as experimental.
