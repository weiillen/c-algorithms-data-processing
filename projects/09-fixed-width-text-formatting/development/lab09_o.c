// EE231000 Lab09. Word Processing
// 112006265, 蔡定宇
// 2025/04/28

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PARAGRAPH_LEN 1500    // Maximum characters per paragraph/line input
#define NUM_TITLE_LINES    6      // Number of lines reserved for document title

char PARA[MAX_PARAGRAPH_LEN];    // Input buffer: holds one line/paragraph read from stdin
int LN = 0;                      // Printed-line counter: increments with each output line
int LW;                          // Total output line width (including 4-char prefix)

// Function   : printLinePrefix
// Purpose    : Print a 4-char prefix for each line; every 5th line shows line number
void printLinePrefix(void);

// Function   : printCenteredLine
// Purpose    : Center and print a text line within the content width (LW - 4)
void printCenteredLine(const char *text, int content_width);

// Function   : printTitleBlock
// Purpose    : Read and center-print the first NUM_TITLE_LINES lines of the document title
void printTitleBlock(int content_width);

// Function   : printBodyParagraphs
// Purpose    : Read remaining input, build paragraphs, and wrap-print each
void printBodyParagraphs(int content_width);

// Function   : wrapParagraph
// Purpose    : Word-wrap a paragraph string to fit within content_width
void wrapParagraph(int content_width, char *paragraph);

int main(int argc, char *argv[])
{
    int content_width;  // Available width for text (LW minus 4 characters for prefix)

    // Parse line width from command-line or default to 80
    if (argc > 1)
        LW = atoi(argv[1]);  // Convert argument to integer for LW
    else
        LW = 80;             // Default line width

    // Validate width (must be between 68 and 80 inclusive)
    if (LW < 68 || LW > 80) {
        fprintf(stderr, "Error: line width must be between 68 and 80.\n");
        return 1;
    }

    content_width = LW - 4;  // Reserve 4 chars for prefix (3 for number + 1 space)

    printTitleBlock(content_width);     // Print the document title
    printBodyParagraphs(content_width); // Print the rest as wrapped paragraphs

    return 0;
}

void printLinePrefix(void)
{
    LN++;  // Increment global line counter

    if (LN % 5 == 0)
        printf("%3d ", LN);  // Every 5th line prints the line number right-aligned
    else
        printf("    ");     // Other lines print 4 spaces
}

void printCenteredLine(const char *text, int content_width)
{
    int title_len;     // Length of the text to be centered
    int left_padding;  // Number of spaces to pad before the text

    title_len = (int)strlen(text);  // Compute text length
    left_padding = (content_width - title_len) / 2;
    if (left_padding < 0)
        left_padding = 0;  // Prevent negative padding

    printLinePrefix();           // Print the line prefix
    while (left_padding-- > 0)
        putchar(' ');            // Print left padding spaces
    printf("%s\n", text);     // Print the centered text
}

void printTitleBlock(int content_width)
{
    int line_idx;  // Index of the current title line (0 to NUM_TITLE_LINES-1)
    int buf_len;   // Length of the string currently in PARA

    for (line_idx = 0; line_idx < NUM_TITLE_LINES; line_idx++) {
        if (!fgets(PARA, MAX_PARAGRAPH_LEN, stdin))
            return;  // Stop if no more input

        buf_len = (int)strlen(PARA);  // Get length including newline
        if (buf_len > 0 && PARA[buf_len - 1] == '\n')
            PARA[--buf_len] = '\0';  // Remove trailing newline

        printCenteredLine(PARA, content_width);  // Center and print the line
    }
}

void printBodyParagraphs(int content_width)
{
    char para_buf[MAX_PARAGRAPH_LEN];  // Buffer to accumulate one paragraph
    char *p = para_buf;               // Write pointer into para_buf
    size_t len = 0;                   // Current length of data in para_buf
    int buf_len;                      // Length of the line read into PARA

    para_buf[0] = '\0';  // Initialize empty paragraph buffer

    while (fgets(PARA, MAX_PARAGRAPH_LEN, stdin)) {
        buf_len = (int)strcspn(PARA, "\n");  // Length up to newline
        PARA[buf_len] = '\0';                // Trim newline in-place

        if (buf_len == 0) {
            // Blank line marks a paragraph boundary
            if (len > 0) {
                wrapParagraph(content_width, para_buf); // Print accumulated paragraph
                p = para_buf;  // Reset write pointer
                len = 0;       // Reset length
                *p = '\0';    // Clear buffer
            }
            printLinePrefix();
            putchar('\n');   // Print a blank line with prefix
        } else {
            // Append word to para_buf in O(1)
            if (len > 0) {
                *p++ = ' ';  // Add space before next word
                len++;
            }
            memcpy(p, PARA, buf_len);  // Copy word
            p += buf_len;              // Advance write pointer
            len += buf_len;            // Update length
            *p = '\0';                // Null-terminate
        }
    }
    // Print last paragraph if any
    if (len > 0)
        wrapParagraph(content_width, para_buf);
}

void wrapParagraph(int content_width, char *paragraph)
{
    char line_buf[MAX_PARAGRAPH_LEN] = "";  // Buffer for current output line
    char *token = strtok(paragraph, " ");   // Split paragraph into words
    int line_len = 0;                        // Current length of line_buf

    while (token) {
        int wlen = (int)strlen(token);  // Length of current word

        if (line_len == 0) {
            strcpy(line_buf, token);   // Start new line with first word
            line_len = wlen;
        } else if (line_len + 1 + wlen <= content_width) {
            line_buf[line_len] = ' ';  // Append space before word
            memcpy(line_buf + line_len + 1, token, wlen);
            line_len += 1 + wlen;      // Update line length
            line_buf[line_len] = '\0';
        } else {
            printLinePrefix();
            puts(line_buf);            // Emit full line
            memcpy(line_buf, token, wlen);  // Start next line
            line_buf[wlen] = '\0';
            line_len = wlen;
        }
        token = strtok(NULL, " ");  // Next word
    }

    if (line_len > 0) {
        printLinePrefix();
        puts(line_buf);  // Print the final line
    }
}
