/*
 * File:    lab09.c
 * Lab:     EE231000 Lab09: Word Processing
 * ID:      112006265, 蔡定宇
 * Date:    2025/04/28
 *
 * Formats text input by centering a title block and wrapping body paragraphs
 * at a specified line width, prefixing each line with optional line numbers.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PARAGRAPH_LEN 1500  /* Maximum length of any input line or accumulated paragraph */
#define NUM_TITLE_LINES      6  /* Number of lines in the title block */

/* Global Variables */
char PARA[MAX_PARAGRAPH_LEN];  /* PARA: global buffer for reading each input line (via fgets) */
int  LN = 0;                   /* LN: global line counter for output prefixes; initialized to 0 */
int  LW;                       /* LW: total output line width (including 4-char prefix); set in main() */

/*
 * Function: printLinePrefix
 * Purpose : Print a 4-character prefix for each output line.
 * Input   : None
 * Output  : Writes either a line number (every 5th line) or spaces to stdout.
 * Side-effects:
 *   - Increments global LN counter.
 */
void printLinePrefix(void)
{
    /* Step 1: Increment the global line counter */
    LN++;

    /* Step 2: Every 5th line, print the line number right-aligned in 3 spaces */
    if (LN % 5 == 0)
        printf("%3d ", LN);
    else
        /* Step 3: Other lines, print 4 spaces as placeholder */
        printf("    ");
}

/*
 * Function: printCenteredLine
 * Purpose : Center a text string within the content width and print it.
 * Input   : text          - null-terminated string to print
 *           content_width - maximum characters available after prefix
 * Output  : One centered line to stdout (with prefix)
 * Side-effects:
 *   - Calls printLinePrefix() to output prefix and update LN.
 */
void printCenteredLine(const char *text, int content_width)
{
    /* Local declarations (C89): */
    int title_len;     /* title_len: length of the input text string */
    int left_pad;      /* left_pad: number of spaces to print before text for centering */
    int i;             /* loop counter for printing padding */

    /* Compute length of the text */
    title_len = (int)strlen(text);

    /* Compute left padding to center text; ensure non-negative */
    left_pad = (content_width - title_len) / 2;
    if (left_pad < 0)
        left_pad = 0;

    /* Step 1: Print the line prefix (updates LN) */
    printLinePrefix();

    /* Step 2: Output left_pad spaces for centering */
    for (i = 0; i < left_pad; i++)
        putchar(' ');

    /* Step 3: Print the text and newline */
    printf("%s\n", text);
}

/*
 * Function: printTitleBlock
 * Purpose : Read the first NUM_TITLE_LINES lines and center-print each.
 * Input   : content_width - width for centering after prefix
 * Output  : NUM_TITLE_LINES centered lines to stdout
 * Side-effects:
 *   - Reads lines from stdin into PARA.
 *   - Calls printCenteredLine(), updating LN.
 */
void printTitleBlock(int content_width)
{
    /* Local declarations (C89): */
    int i;    /* i: loop index for each title line */
    int len;  /* len: length of the line read into PARA */

    for (i = 0; i < NUM_TITLE_LINES; i++) {
        /* Step 1: Read a line from stdin into PARA buffer */
        if (!fgets(PARA, MAX_PARAGRAPH_LEN, stdin))
            return;  /* Exit if no more input */

        /* Step 2: Trim trailing newline character */
        len = (int)strlen(PARA);
        if (len > 0 && PARA[len - 1] == '\n') {
            PARA[len - 1] = '\0';
            len--;
        }

        /* Step 3: Center and print this title line */
        printCenteredLine(PARA, content_width);
    }
}

/*
 * Function: wrapParagraph
 * Purpose : Word-wrap a paragraph to fit within content_width.
 * Input   : content_width - max chars per line after prefix
 *           paragraph     - mutable string containing full paragraph
 * Output  : Wrapped lines to stdout (each with prefix)
 * Side-effects:
 *   - Modifies paragraph via strtok().
 *   - Calls printLinePrefix(), updating LN.
 */
void wrapParagraph(int content_width, char *paragraph)
{
    /* Local declarations (C89): */
    char line_buf[MAX_PARAGRAPH_LEN]; /* line_buf: buffer for building current output line */
    int  line_len;                    /* line_len: current length of text in line_buf */
    char *token;                      /* token: next word from paragraph */
    int  wlen;                        /* wlen: length of the current token */
    
    /* Initialize line buffer */
    line_buf[0] = '\0';
    line_len = 0;

    /* Tokenize paragraph by spaces into words */
    token = strtok(paragraph, " ");
    while (token) {
        wlen = (int)strlen(token);

        if (line_len == 0) {
            /* Step A: First word in new line */
            strcpy(line_buf, token);
            line_len = wlen;
        }
        else if (line_len + 1 + wlen <= content_width) {
            /* Step B: Word fits on current line -> append with space */
            line_buf[line_len] = ' ';
            memcpy(line_buf + line_len + 1, token, wlen);
            line_len += wlen + 1;
            line_buf[line_len] = '\0';
        }
        else {
            /* Step C: Word doesn't fit -> emit current line */
            printLinePrefix();
            puts(line_buf);
            /* Start next line with this word */
            strcpy(line_buf, token);
            line_len = wlen;
        }

        /* Next word */
        token = strtok(NULL, " ");
    }

    /* Step D: Print any remaining text in line_buf */
    if (line_len > 0) {
        printLinePrefix();
        puts(line_buf);
    }
}

/*
 * Function: printBodyParagraphs
 * Purpose : Read remaining input, split into paragraphs, and wrap each.
 * Input   : content_width - width for each line after prefix
 * Output  : Wrapped paragraphs to stdout, preserving blank lines.
 * Side-effects:
 *   - Reads lines from stdin into PARA.
 *   - Accumulates text into para_buf, calls wrapParagraph(), updating LN.
 */
void printBodyParagraphs(int content_width)
{
    /* Local declarations (C89): */
    char        para_buf[MAX_PARAGRAPH_LEN]; /* para_buf: accumulator for one paragraph */
    char       *p;                            /* p: pointer to next free position in para_buf */
    size_t      len;                          /* len: current length of text in para_buf */
    int         l;                            /* l: length up to newline in PARA */

    /* Initialize paragraph buffer */
    para_buf[0] = '\0';
    p   = para_buf;
    len = 0;

    /* Read each line until EOF */
    while (fgets(PARA, MAX_PARAGRAPH_LEN, stdin)) {
        /* Determine length up to newline */
        l = (int)strcspn(PARA, "\n");
        PARA[l] = '\0';

        if (l == 0) {
            /* Blank line -> paragraph break */
            if (len > 0) {
                /* Wrap and output accumulated paragraph */
                wrapParagraph(content_width, para_buf);
                /* Reset accumulator */
                p   = para_buf;
                len = 0;
                *p  = '\0';
            }
            /* Output the blank line prefix+newline */
            printLinePrefix();
            putchar('\n');
        }
        else {
            /* Non-blank line -> append to paragraph buffer */
            if (len > 0) {
                *p++ = ' ';  /* Separator space between lines */
                len++;
            }
            memcpy(p, PARA, l);
            p   += l;
            len += l;
            *p = '\0';
        }
    }

    /* After EOF: wrap leftover paragraph if present */
    if (len > 0)
        wrapParagraph(content_width, para_buf);
}

/*
 * Function: main
 * Purpose : Parse optional line-width argument and drive title/body formatting.
 * Input   : argc, argv - command-line args (argv[1] optional width)
 * Output  : Formatted text to stdout; error to stderr on invalid width.
 * Return  : 0 on success, 1 if width not in [68,80].
 * Side-effects:
 *   - Sets global LW, reads stdin, calls title/body functions.
 */
int main(int argc, char *argv[])
{
    /* Local declarations (C89): */
    int content_width;  /* content_width: available width after 4-char prefix */

    /* Determine total line width LW (argv[1] if provided, else default 80) */
    if (argc > 1)
        LW = atoi(argv[1]);  /* Convert argument to integer */
    else
        LW = 80;             /* Default width */

    /* Validate width range */
    if (LW < 68 || LW > 80) {
        fprintf(stderr, "Error: line width must be between 68 and 80.\n");
        return 1;
    }

    /* Compute width available after 4-char prefix */
    content_width = LW - 4;

    /* Print the centered title block */
    printTitleBlock(content_width);
    /* Print wrapped body paragraphs */
    printBodyParagraphs(content_width);

    return 0;
}
