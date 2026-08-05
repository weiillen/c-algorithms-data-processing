// EE231000 Lab09. Word Processing
// 112006265, 蔡定宇
// 2025/04/28

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXPARA 1500

char PARA[MAXPARA];   /* holds one input line (title or paragraph) */
int  LN = 0;          /* printed‐line counter */
int  LW;              /* total output line width, set from argv */

void print_prefix(void)
{
    /* every call represents a new output line */
    LN++;
    if (LN % 5 == 0)
        /* right‐aligned 3 digits + space */
        printf("%3d ", LN);
    else
        /* same width (4 spaces) when no number */
        printf("    ");
}

int main(int argc, char *argv[])
{
    int  W;            /* content width = LW − 4 */
    int  i, len, pad;
    char *words[MAXPARA];
    int  wcount;
    char linebuf[MAXPARA];
    int  cur_len;
    char *tok;

    /* 1) Read LW from command line (default 80).  Assume 68 ≤ LW ≤ 80. */
    if (argc > 1)
        LW = atoi(argv[1]);
    else
        LW = 80;
    W = LW - 4;

    /* 2) First six lines: center the text (excluding the 4‐char prefix) */
    for (i = 0; i < 6; i++) {
        if (fgets(PARA, MAXPARA, stdin) == NULL)
            break;

        /* strip trailing newline */
        len = strlen(PARA);
        if (len > 0 && PARA[len-1] == '\n') {
            PARA[--len] = '\0';
        }

        /* compute left padding; clamp to zero if title is too long */
        pad = (W - len) / 2;
        if (pad < 0) pad = 0;

        /* print line‐number prefix */
        print_prefix();

        /* print centering spaces + the title text */
        for (; pad > 0; pad--) putchar(' ');
        printf("%s\n", PARA);
    }

    /* 3) Remaining lines: paragraphs separated by blank lines */
    while (fgets(PARA, MAXPARA, stdin) != NULL) {
        /* a completely blank input line => emit a blank output line */
        if (PARA[0] == '\n') {
            print_prefix();
            putchar('\n');
            continue;
        }

        /* else, strip newline and split into words */
        len = strlen(PARA);
        if (PARA[len-1] == '\n')
            PARA[--len] = '\0';

        /* tokenize on spaces */
        wcount = 0;
        tok = strtok(PARA, " ");
        while (tok != NULL) {
            words[wcount++] = tok;
            tok = strtok(NULL, " ");
        }

        /* now word‐wrap into lines of max width W */
        cur_len = 0;
        for (i = 0; i < wcount; i++) {
            int wl = strlen(words[i]);

            if (cur_len == 0) {
                /* first word on new line */
                strcpy(linebuf, words[i]);
                cur_len = wl;
            }
            else if (cur_len + 1 + wl <= W) {
                /* fits if we prepend a space */
                linebuf[cur_len] = ' ';
                strcpy(linebuf + cur_len + 1, words[i]);
                cur_len += 1 + wl;
            }
            else {
                /* flush current line */
                print_prefix();
                printf("%s\n", linebuf);

                /* start a fresh line with this word */
                strcpy(linebuf, words[i]);
                cur_len = wl;
            }
        }

        /* flush any leftover text */
        if (cur_len > 0) {
            print_prefix();
            printf("%s\n", linebuf);
        }
    }

    return 0;
}
