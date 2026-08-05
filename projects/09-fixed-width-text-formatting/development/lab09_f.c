// EE231000 Lab09. Word Processing
// 112006265, 蔡定宇
// 2025/04/28

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PARAGRAPH_LEN 1500	// Maximum characters per paragraph/line input

#define NUM_TITLE_LINES 6		// Number of lines reserved for
								//   document title

char PARA[MAX_PARAGRAPH_LEN];	// Input buffer
								//   holds one line/paragraph read
int LN = 0;						// Printed-line counter
								//   increments with each output line
int LW;							// Total output line width 
								//   (including 4-char prefix)


// Function   : printLinePrefix
// Purpose    : Print a 4-char prefix for each line
// 				  every 5th line shows line number
void printLinePrefix(void);


// Function   : printCenteredLine
// Purpose    : Center and print a text line
// 				  within the content width (LW - 4)
void printCenteredLine(const char *text, int content_width);


// Function   : printTitleBlock
// Purpose    : Read the first NUM_TITLE_LINES
// 				  and center-print each
void printTitleBlock(int content_width);


// Function   : printBodyParagraphs
// Purpose    : Read remaining input, accumulate into paragraphs 
// 				  and wrap-print each
void printBodyParagraphs(int content_width);


// Function   : wrapParagraph
// Purpose    : Word-wrap a paragraph string to fit within content_width
void wrapParagraph(int content_width, const char *paragraph);


int main(int argc, char *argv[])
{
	int content_width;	// Printable width: LW - 4 chars for prefix

	// Parse line width from command-line or default to 80
	if (argc > 1)
		LW = atoi(argv[1]);
	else
		LW = 80;

	// Validate width (must be between 68 and 80 inclusive)
	if (LW < 68 || LW > 80) {
		fprintf(stderr, "Error: line width must be between 68 and 80.\n");
		return 1;
	}
	
	// Reserve 4 chars for prefix
	content_width = LW - 4;
	
	// Print document title (first NUM_TITLE_LINES lines)
	printTitleBlock(content_width);

	// Print the rest of the text, wrapped into paragraphs
	printBodyParagraphs(content_width);

	return 0;
}


// Function   : printLinePrefix
// Purpose    : Print a 4-char prefix for each line
// 				  every 5th line shows line number
// Input      : None
// Output     : A 4-character prefix ("...X.")
// Side-effect: Increments LN
void printLinePrefix(void)
{
	LN++;

	if (LN % 5 == 0)
		// Every 5th line shows the line number right-aligned in 3 spaces
		printf("%3d ", LN);
	else
		// Other lines show 4 spaces
		printf("    ");
}


// Function   : printCenteredLine
// Purpose    : Center and print a text line
// 				  within the content width (LW - 4)
// Input      : const char *text
// 				  text to be centered and printed
// Output     : One centered line
// Side-effect: Calls printLinePrefix()
// 				  prints padding and text
void printCenteredLine(const char *text, int content_width)
{
	int title_len;		// Length of text
	int left_padding;	// Spaces to print before text

	// Compute text length and required left padding
	title_len = (int) strlen(text);
	left_padding = (content_width - title_len) / 2;
	if (left_padding < 0)
		left_padding = 0;
	
	// Print prefix, padding, then the text
	printLinePrefix();
	while (left_padding-- > 0)
		putchar(' ');
	printf("%s\n", text);

}


// Function   : printTitleBlock
// Purpose    : Read the first NUM_TITLE_LINES
// 				  and center-print each
// Input      : int content_width
// 				  available width for centered text
// Output     : NUM_TITLE_LINES printed lines
// Side-effect: Reads PARA, trims newline, updates LN
void printTitleBlock(int content_width)
{
	int line_idx;		// Counts line of title read
	int buf_len;		// Length of current input in PARA

	for (line_idx = 0; line_idx < NUM_TITLE_LINES; line_idx++) {
		// Read one line into PARA
		if (!fgets(PARA, MAX_PARAGRAPH_LEN, stdin))
			return;
		
		// Trim trailing newline
		buf_len = (int)strlen(PARA);
		if (buf_len > 0 && PARA[buf_len - 1] == '\n')
			PARA[--buf_len] = '\0';

		// Print centered
		printCenteredLine(PARA, content_width);
	}
}


// Function   : printBodyParagraphs
// Purpose    : Read remaining input, accumulate into paragraphs 
// 				  and wrap-print each
// Input      : int content_width
// 				  available width per line after prefix
// Output     : Wrapped paragraphs printed line-by-line
// Side-effect: Reads PARA, builds local paragraph buffer, updates LN
void printBodyParagraphs(int content_width)
{
	char para_buf[MAX_PARAGRAPH_LEN] = "";	// Collects line
											//   into one paragraph
	int buf_len;							// Length of current input in PARA

	// Read the rest of input line by line
	while (fgets(PARA, MAX_PARAGRAPH_LEN, stdin)) {
		buf_len = (int)strlen(PARA);
		// Trim newline
		if (buf_len > 0 && PARA[buf_len - 1] == '\n')
			PARA[--buf_len] = '\0';

		if (buf_len == 0) {
			// Empty line: paragraph boundary
			if (para_buf[0] != '\0') {
				wrapParagraph(content_width, para_buf);
				para_buf[0] = '\0';
			}

			// Print blank line with prefix
			printLinePrefix();
			putchar('\n');
		} else {
			// Append word and space to accumulator
			if (para_buf[0] != '\0')
				strcat(para_buf, " ");
		
			strcat(para_buf, PARA);
		}
	}

	// Wrap any trailing paragraph
	if (para_buf[0] != '\0')
		wrapParagraph(content_width, para_buf);
}


// Function   : wrapParagraph
// Purpose    : Word-wrap a paragraph string to fit within content_width
// Input      : int content_width
// 				  max chars per output line
// 				const char *paragraph
// 				  paragraph text to wrap
// Output     : One or more wrapped lines
// Side-effect: Uses local buffers, calls printLinePrefix()
void wrapParagraph(int content_width, const char *paragraph)
{
	char copy_buf[MAX_PARAGRAPH_LEN];	// Mutable copy for tokenizing
	char *words[MAX_PARAGRAPH_LEN];		// Pointers to each word
	char line_buf[MAX_PARAGRAPH_LEN];	// Current output line
	int num_words = 0;					// Count of words in paragraph
	int word_index;						// Loop index over words
	int line_len = 0;					// Length of text in line_buf
	char *token;						// Result of strtok()

	// Make a writable copy of paragraph
	strncpy(copy_buf, paragraph, MAX_PARAGRAPH_LEN);
	copy_buf[MAX_PARAGRAPH_LEN - 1] = '\0';

	// Tokenize into words[]
	token = strtok(copy_buf, " ");
	while (token) {
		words[num_words++] = token;
		token = strtok(NULL, " ");
	}

	// Build and print lines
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
			// Print full line
			printLinePrefix();
			printf("%s\n", line_buf);
			
			// Start new line
			strcpy(line_buf, words[word_index]);
			line_len = wlen;
		}
	}

	// Print last line if any
	if (line_len > 0) {
		printLinePrefix();
		printf("%s\n", line_buf);	
	}
}
