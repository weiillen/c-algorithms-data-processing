// EE231000 Lab09. Word Processing
// 112006265, 蔡定宇
// 2025/04/28

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXPARA 1500

char PARA[MAXPARA];   /* input buffer */
int  LN = 0;          /* printed-line counter */
int  LW;              /* line width from argv */

void  print_prefix(void);
void  print_centered(const char *s, int width);
void  process_titles(int width);
void  process_body(int width);
void  wrap_para(int width);

int main(int argc, char *argv[])
{
    int W;

    /* 1) Read LW from command line (default 80) */
    if (argc > 1)
        LW = atoi(argv[1]);
    else
        LW = 80;
    W = LW - 4;  /* reserve 4 chars for prefix */

    /* 2) Title block (first 6 lines, centered) */
    process_titles(W);

    /* 3) Remaining paragraphs */
    process_body(W);

    return 0;
}

/* Emit a 4-col prefix: right-aligned digits on every 5th line, spaces otherwise */
void print_prefix(void)
{
    LN++;
    if (LN % 5 == 0)
        printf("%3d ", LN);
    else
        printf("    ");
}

/* Center s in a field of width w (w = LW–4) */
void print_centered(const char *s, int w)
{
    int len = (int)strlen(s);
    int pad = (w - len) / 2;
    if (pad < 0) pad = 0;

    print_prefix();
    while (pad--) putchar(' ');
    printf("%s\n", s);
}

/* Read and print exactly 6 title lines, centered */
void process_titles(int width)
{
    int i, len;
    for (i = 0; i < 6; i++) {
        if (!fgets(PARA, MAXPARA, stdin))
            return;
        len = (int)strlen(PARA);
        if (len && PARA[len - 1] == '\n')
            PARA[--len] = '\0';
        print_centered(PARA, width);
    }
}

/* Read the rest of the file as paragraphs (blank-line separated) */
void process_body(int width)
{
    while (fgets(PARA, MAXPARA, stdin)) {
        if (PARA[0] == '\n') {
            /* preserve blank line */
            print_prefix();
            putchar('\n');
        }
        else {
            int len = (int)strlen(PARA);
            if (PARA[len - 1] == '\n')
                PARA[--len] = '\0';
            wrap_para(width);
        }
    }
}

/* Word-wrap PARA into lines ≤ width, breaking only on spaces */
void wrap_para(int width)
{
    char *words[MAXPARA];
    int wcount = 0, i;
    char *tok = strtok(PARA, " ");
    while (tok) {
        words[wcount++] = tok;
        tok = strtok(NULL, " ");
    }

    char buf[MAXPARA];
    int cur = 0;
    for (i = 0; i < wcount; i++) {
        int wlen = (int)strlen(words[i]);
        if (cur == 0) {
            /* first word on new line */
            strcpy(buf, words[i]);
            cur = wlen;
        }
        else if (cur + 1 + wlen <= width) {
            buf[cur] = ' ';
            strcpy(buf + cur + 1, words[i]);
            cur += 1 + wlen;
        }
        else {
            /* flush current line */
            print_prefix();
            printf("%s\n", buf);
            /* start next line */
            strcpy(buf, words[i]);
            cur = wlen;
        }
    }

    /* flush any leftover text */
    if (cur > 0) {
        print_prefix();
        printf("%s\n", buf);
    }
}
