// EE231000 Lab09. Word Processing
// 112006265, 蔡定宇
// 2025/04/28

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ======================= CONSTANTS =======================
#define MAX_PARAGRAPH_LEN 1500    // Maximum characters per paragraph or line input
#define NUM_TITLE_LINES    6       // Number of lines reserved for document title

// ======================= GLOBAL VARIABLES =======================
char PARA[MAX_PARAGRAPH_LEN];   /* input buffer: holds one line or paragraph read from stdin */
int  LN = 0;                     /* printed-line counter: increments with each output line */
int  LW;                         /* total output line width (including 4-char prefix) */

// ======================= FUNCTION DECLARATIONS =======================

// Function: print_line_prefix
// Purpose : Print a 4-character prefix for each line: every 5th line shows line number
// Input   : None
// Output  : A 4-character prefix to stdout ("   X ")
// Side-effect: Increments LN
void print_line_prefix(void);

// Function: print_centered_line
// Purpose : Center and print a text line within the content width (LW - 4)
// Input   : const char *text        — text to be centered and printed
//           int content_width       — number of characters available for text
// Output  : One centered line to stdout (with prefix)
// Side-effect: Calls print_line_prefix(), prints padding and text
void print_centered_line(const char *text, int content_width);

// Function: print_title_block
// Purpose : Read the first NUM_TITLE_LINES from stdin and center-print each
// Input   : int content_width       — available width for centered text
// Output  : NUM_TITLE_LINES printed lines
// Side-effect: Reads PARA, trims newline, updates LN
void print_title_block(int content_width);

// Function: print_body_paragraphs
// Purpose : Read remaining input, accumulate into paragraphs, and wrap-print each
// Input   : int content_width       — available width per line after prefix
// Output  : Wrapped paragraphs printed line-by-line
// Side-effect: Reads PARA, builds local paragraph buffer, updates LN
void print_body_paragraphs(int content_width);

// Function: wrap_paragraph_to_lines
// Purpose : Word-wrap a paragraph string to fit within content_width
// Input   : int content_width       — max chars per output line
//           const char *paragraph   — paragraph text to wrap
// Output  : One or more wrapped lines to stdout
// Side-effect: Uses local buffers, calls print_line_prefix()
void wrap_paragraph_to_lines(int content_width, const char *paragraph);

// ======================= MAIN FUNCTION =======================
int main(int argc, char *argv[])
{
    int content_width;    /* printable width: LW minus 4 chars for prefix */

    /* Parse line width from command-line or default to 80 */
    if (argc > 1) {
        LW = atoi(argv[1]);
    } else {
        LW = 80;
    }

    /* Validate width (must be between 68 and 80 inclusive) */
    if (LW < 68 || LW > 80) {
        fprintf(stderr, "Error: line width must be between 68 and 80.\n");
        return 1;
    }

    content_width = LW - 4;  /* reserve 4 chars for prefix */

    /* Print document title (first NUM_TITLE_LINES lines) */
    print_title_block(content_width);
    /* Print the rest of the text, wrapped into paragraphs */
    print_body_paragraphs(content_width);

    return 0;
}

// ======================= FUNCTION DEFINITIONS =======================

void print_line_prefix(void)
{
    LN++;
    if (LN % 5 == 0) {
        /* Every 5th line shows the line number right-aligned in 3 spaces */
        printf("%3d ", LN);
    } else {
        /* Other lines show 4 spaces */
        printf("    ");
    }
}

void print_centered_line(const char *text, int content_width)
{
    int title_len;       /* length of text */
    int left_padding;    /* spaces to print before text */

    /* Compute text length and required left padding */
    title_len   = (int)strlen(text);
    left_padding = (content_width - title_len) / 2;
    if (left_padding < 0) {
        left_padding = 0;
    }

    /* Print prefix, padding, then the text */
    print_line_prefix();
    while (left_padding-- > 0) {
        putchar(' ');
    }
    printf("%s\n", text);
}

void print_title_block(int content_width)
{
    int line_idx;   /* counts lines of title read */
    int buf_len;    /* length of current input in PARA */

    for (line_idx = 0; line_idx < NUM_TITLE_LINES; line_idx++) {
        /* Read one line into PARA */
        if (!fgets(PARA, MAX_PARAGRAPH_LEN, stdin)) {
            return;
        }
        /* Trim trailing newline */
        buf_len = (int)strlen(PARA);
        if (buf_len > 0 && PARA[buf_len - 1] == '\n') {
            PARA[--buf_len] = '\0';
        }
        /* Print centered */
        print_centered_line(PARA, content_width);
    }
}

void print_body_paragraphs(int content_width)
{
    char paragraph_accumulator[MAX_PARAGRAPH_LEN] = "";  /* collects lines into one paragraph */
    int buf_len;   /* length of current input in PARA */

    /* Read the rest of input line by line */
    while (fgets(PARA, MAX_PARAGRAPH_LEN, stdin)) {
        buf_len = (int)strlen(PARA);
        /* Trim newline */
        if (buf_len > 0 && PARA[buf_len - 1] == '\n') {
            PARA[--buf_len] = '\0';
        }
        if (buf_len == 0) {
            /* Empty line: paragraph boundary */
            if (paragraph_accumulator[0] != '\0') {
                wrap_paragraph_to_lines(content_width, paragraph_accumulator);
                paragraph_accumulator[0] = '\0';
            }
            /* Print blank line with prefix */
            print_line_prefix();
            putchar('\n');
        } else {
            /* Append word and space to accumulator */
            if (paragraph_accumulator[0] != '\0') {
                strcat(paragraph_accumulator, " ");
            }
            strcat(paragraph_accumulator, PARA);
        }
    }
    /* Wrap any trailing paragraph */
    if (paragraph_accumulator[0] != '\0') {
        wrap_paragraph_to_lines(content_width, paragraph_accumulator);
    }
}

void wrap_paragraph_to_lines(int content_width, const char *paragraph)
{
    char copy_buf[MAX_PARAGRAPH_LEN];        /* mutable copy for tokenizing */
    char *words[MAX_PARAGRAPH_LEN];          /* pointers to each word */
    char line_buf[MAX_PARAGRAPH_LEN];        /* current output line */
    int  num_words = 0;                      /* count of words in paragraph */
    int  word_index;                         /* loop index over words */
    int  line_len = 0;                       /* length of text in line_buf */
    char *token;                             /* result of strtok() */

    /* Make a writable copy of paragraph */
    strncpy(copy_buf, paragraph, MAX_PARAGRAPH_LEN);
    copy_buf[MAX_PARAGRAPH_LEN - 1] = '\0';

    /* Tokenize into words[] */
    token = strtok(copy_buf, " ");
    while (token) {
        words[num_words++] = token;
        token = strtok(NULL, " ");
    }

    /* Build and print lines */
    line_buf[0] = '\0';
    for (word_index = 0; word_index < num_words; word_index++) {
        int wlen = (int)strlen(words[word_index]);
        if (line_len == 0) {
            strcpy(line_buf, words[word_index]);
            line_len = wlen;
        } else if (line_len + 1 + wlen <= content_width) {
            line_buf[line_len] = ' ';
            strcpy(line_buf + line_len + 1, words[word_index]);
            line_len += 1 + wlen;
        } else {
            /* Print full line */
            print_line_prefix();
            printf("%s\n", line_buf);
            /* Start new line */
            strcpy(line_buf, words[word_index]);
            line_len = wlen;
        }
    }
    /* Print last line if any */
    if (line_len > 0) {
        print_line_prefix();
        printf("%s\n", line_buf);
    }
}
