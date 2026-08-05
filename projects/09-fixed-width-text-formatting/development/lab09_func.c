// EE231000 Lab09. Word Processing (Modularized)
// 112006265, 蔡定宇
// 2025/04/28

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXPARA 1500

char PARA[MAXPARA];   /* input buffer for each raw line */
int  LN = 0;          /* printed‐line counter */
int  LW;              /* total output line width */

void print_prefix(void);
void print_centered(const char *s, int width);
void process_titles(int width);
void process_body(int width);
void wrap_para(const char *p, int width);
int  is_page_number(const char *s);

int main(int argc, char *argv[])
{
    int W;

    /* read line width from argv (default 80) */
    if (argc > 1)
        LW = atoi(argv[1]);
    else
        LW = 80;
    W = LW - 4;  /* reserve 3 digits+space for line numbers */

    process_titles(W);
    process_body(W);

    return 0;
}

/* print line number every 5th line, else spaces */
void print_prefix(void)
{
    LN++;
    if (LN % 5 == 0)
        printf("%3d ", LN);
    else
        printf("    ");
}

/* center string s in width w */
void print_centered(const char *s, int w)
{
    int len = (int)strlen(s);
    int pad = (w - len) / 2;
    if (pad < 0) pad = 0;
    print_prefix();
    while (pad--) putchar(' ');
    printf("%s\n", s);
}

/* print first 6 lines, centered */
void process_titles(int width)
{
    int i, len;
    for (i = 0; i < 6; i++) {
        if (fgets(PARA, MAXPARA, stdin) == NULL)
            return;
        len = (int)strlen(PARA);
        if (len && PARA[len-1] == '\n')
            PARA[--len] = '\0';
        print_centered(PARA, width);
    }
}

/* read rest as paragraphs separated by blank lines, skipping page numbers */
void process_body(int width)
{
    char para_buf[MAXPARA * 2];
    int  para_len = 0;
    while (fgets(PARA, MAXPARA, stdin)) {
        /* blank line -> end of paragraph */
        if (PARA[0] == '\n') {
            if (para_len > 0) {
                para_buf[para_len] = '\0';
                wrap_para(para_buf, width);
                para_len = 0;
            }
            /* output blank line */
            print_prefix();
            putchar('\n');
        }
        else {
            int len = (int)strlen(PARA);
            if (len && PARA[len-1] == '\n')
                PARA[--len] = '\0';
            /* skip lines that are just page numbers */
            if (is_page_number(PARA))
                continue;
            /* append space if continuing paragraph */
            if (para_len > 0 && para_len + 1 < sizeof(para_buf))
                para_buf[para_len++] = ' ';
            /* append this line */
            strncpy(para_buf + para_len, PARA, sizeof(para_buf) - para_len);
            para_len += strlen(PARA);
        }
    }
    /* last paragraph at EOF */
    if (para_len > 0) {
        para_buf[para_len] = '\0';
        wrap_para(para_buf, width);
    }
}

/* return 1 if s contains only digits and spaces */
int is_page_number(const char *s)
{
    const char *p = s;
    while (*p) {
        if (*p != ' ' && (*p < '0' || *p > '9'))
            return 0;
        p++;
    }
    return 1;
}

/* wrap single unbroken paragraph p into lines ≤ width */
void wrap_para(const char *p, int width)
{
    char *words[MAXPARA];
    int   wcount = 0, i;
    char  tmp[MAXPARA];
    strcpy(tmp, p);
    char *tok = strtok(tmp, " ");
    while (tok && wcount < MAXPARA) {
        words[wcount++] = tok;
        tok = strtok(NULL, " ");
    }

    char line[MAXPARA];
    int  cur = 0;
    for (i = 0; i < wcount; i++) {
        int wlen = (int)strlen(words[i]);
        if (cur == 0) {
            strcpy(line, words[i]);
            cur = wlen;
        }
        else if (cur + 1 + wlen <= width) {
            line[cur] = ' ';
            strcpy(line + cur + 1, words[i]);
            cur += 1 + wlen;
        }
        else {
            print_prefix();
            printf("%s\n", line);
            strcpy(line, words[i]);
            cur = wlen;
        }
    }
    if (cur > 0) {
        print_prefix();
        printf("%s\n", line);
    }
}
