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
void wrap_para(int width, const char *text);


int main(int argc, char *argv[])
{
    int W;

    if (argc > 1)
        LW = atoi(argv[1]);
    else
        LW = 80;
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
    char buffer[MAXPARA] = "";
    int len;

    while (fgets(PARA, MAXPARA, stdin)) {
        len = (int)strlen(PARA);
        if (len > 0 && PARA[len - 1] == '\n')
            PARA[--len] = '\0';

        if (len == 0) {
            if (buffer[0] != '\0') {
                wrap_para(width, buffer);
                buffer[0] = '\0';
            }
            print_prefix();
            putchar('\n');
        } else {
            if (buffer[0] != '\0')
                strcat(buffer, " ");
            strcat(buffer, PARA);
        }
    }

    if (buffer[0] != '\0') {
        wrap_para(width, buffer);
    }
}


void wrap_para(int width, const char *text)
{
    char para_copy[MAXPARA];
    strncpy(para_copy, text, MAXPARA);
    para_copy[MAXPARA - 1] = '\0';

    char *words[MAXPARA];
    int wcount = 0, i;
    char *tok = strtok(para_copy, " ");
    while (tok) {
        words[wcount++] = tok;
        tok = strtok(NULL, " ");
    }

    char buf[MAXPARA];
    int cur = 0;
    for (i = 0; i < wcount; i++) {
        int wlen = (int)strlen(words[i]);
        if (cur == 0) {
            strcpy(buf, words[i]);
            cur = wlen;
        } else if (cur + 1 + wlen <= width) {
            buf[cur] = ' ';
            strcpy(buf + cur + 1, words[i]);
            cur += 1 + wlen;
        } else {
            print_prefix();
            printf("%s\n", buf);
            strcpy(buf, words[i]);
            cur = wlen;
        }
    }

    if (cur > 0) {
        print_prefix();
        printf("%s\n", buf);
    }
}
