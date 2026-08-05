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

    /* Enforce required range: 68 ≤ LW ≤ 80 */
    if (LW < 68 || LW > 80) {
        fprintf(stderr, "Error: LW must be between 68 and 80.\n");
        return 1;
    }

    /* Subtract 4 for the prefix (3-digit line number + 1 space) */
    W = LW - 4;

    process_titles(W);
    process_body(W);

    return 0;
}

void print_prefix(void)
{
    LN++;
    if (LN % 5 == 0)
        printf("%3d ", LN);
    else
        printf("    ");
}

void print_centered(const char *s, int w)
{
    int len = (int)strlen(s);
    int pad = (w - len) / 2;
    if (pad < 0) pad = 0;

    print_prefix();
    while (pad--) putchar(' ');
    printf("%s\n", s);
}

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

void process_body(int width)
{
    while (fgets(PARA, MAXPARA, stdin)) {
        if (PARA[0] == '\n') {
            print_prefix();
            putchar('\n');
        } else {
            int len = (int)strlen(PARA);
            if (PARA[len - 1] == '\n')
                PARA[--len] = '\0';
            wrap_para(width);
        }
    }
}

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
    memset(buf, 0, sizeof(buf));

    for (i = 0; i < wcount; i++) {
        int wlen = (int)strlen(words[i]);

        if (cur == 0) {
            for (int j = 0; j < wlen; j++) {
                if (words[i][j] != ' ') buf[cur++] = words[i][j];
            }
        }
        else if (cur + 1 + wlen <= width) {
            buf[cur++] = ' ';
            for (int j = 0; j < wlen; j++) {
                if (words[i][j] != ' ') buf[cur++] = words[i][j];
            }
        }
        else {
            while (cur > 0 && buf[cur - 1] == ' ') buf[--cur] = '\0';
            buf[cur] = '\0';
            print_prefix();
            printf("%s\n", buf);
            memset(buf, 0, sizeof(buf));
            cur = 0;
            for (int j = 0; j < wlen; j++) {
                if (words[i][j] != ' ') buf[cur++] = words[i][j];
            }
        }
    }

    if (cur > 0) {
        while (cur > 0 && buf[cur - 1] == ' ') buf[--cur] = '\0';
        buf[cur] = '\0';
        print_prefix();
        printf("%s\n", buf);
    }
}
