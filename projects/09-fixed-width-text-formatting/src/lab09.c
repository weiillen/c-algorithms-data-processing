// EE231000 Lab09. Word Processing
// 112006265, 蔡定宇
// 2025/04/28

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PARAGRAPH_LEN 1500	// Maximum length of input line/paragraph

#define NUM_TITLE_LINES 6		// Number of lines in the title block

char PARA[MAX_PARAGRAPH_LEN];	// Buffer to hold each input line

int LN = 0;						// Line counter for output prefixes
int LW;							// Total output line width 
								//   (including 4-char prefix)

// Function: printLinePrefix
// Purpose : Print a 4-char prefix for each output line
void printLinePrefix(void);


// Function: printCenteredLine
// Purpose : Center a text string within the content width and print it
void printCenteredLine(const char *text, int content_width);


// Function: printTitleBlock
// Purpose : Read the first NUM_TITLE_LINES lines and center print each
void printTitleBlock(int content_width);


// Function: printBodyParagraphs
// Purpose : Read remaining input, split into paragraphs
// 			  and wrap each paragraph
void printBodyParagraphs(int content_width);


// Function: wrapParagraph
// Purpose : Word-wrap a paragraph to fit within content_width
void wrapParagraph(int content_width, char *paragraph);


int main(int argc, char *argv[])
{
	int content_width;	// Available width for text
						//   LW - 4 chars for prefix

	// Determine total line width LW
	if (argc > 1)
		LW = atoi(argv[1]);
	else
		LW = 80;

	// Validate width range
	if (LW < 68 || LW > 80) {
		fprintf(stderr, "Error: line width must be between 68 and 80.\n");
		return 1;
	}
	
	// Compute width available after 4-char prefix
	content_width = LW - 4;
	
	// Print the centered title block
	printTitleBlock(content_width);

	// Print wrapped body paragraphs
	printBodyParagraphs(content_width);

	return 0;
}


// Function    : printLinePrefix
// Purpose     : Print a 4-char prefix for each output line
// Input       : None
// Output      : Writes either a line number (every 5th line) or spaces
// Side-effects: Increments global LN
void printLinePrefix(void)
{
	LN++;

	// Every 5th line, prints line number right-aligned in 3 spaces
	if (LN % 5 == 0)
		printf("%3d ", LN);
	else
		// Other lines, print 4 spaces as placeholder
		printf("    ");
}


// Function    : printCenteredLine
// Purpose     : Center a text string within the content width and print it
// Input       : text 
// 				 - null-terminated string to print
// 				 content_width 
// 				 - maximum characters available after prefix
// Output      : One centered line (with prefix)
// Side-effects: Calls printLinePrefix() to output prefix 
// 				 Updating LN
void printCenteredLine(const char *text, int content_width)
{
	int title_len;		// Length of the input text string
	int left_padding;	// Number of spaces to print before text 
						//   for centering
	int i;				// Loop counter for printing padding

	// Compute length of the text
	title_len = (int)strlen(text);

	// Compute left padding to center text; ensure non-negative
	left_padding = (content_width - title_len) / 2;
	if (left_padding < 0)
		left_padding = 0;
	
	// Print the line prefix (updates LN)
	printLinePrefix();

	// Output left_padding spaces for centering
	for (i = 0; i < left_padding; i++)
		putchar(' ');

	// Print the text and newline
	printf("%s\n", text);

}


// Function    : printTitleBlock
// Purpose     : Read the first NUM_TITLE_LINES lines and center print each
// Input       : content_width 
// 				 - width for centering after prefix
// Output      : NUM_TITLE_LINES centered lines
// Side-effects: Reads lines
// 				 Calls printCenteredLine(), updating LN
void printTitleBlock(int content_width)
{
	int line_idx;		// loop index for each title line
	int len;			// length of the line read into PARA

	for (line_idx = 0; line_idx < NUM_TITLE_LINES; line_idx++) {
		// Read a line into PARA buffer
		if (!fgets(PARA, MAX_PARAGRAPH_LEN, stdin))
			return;
		
		// Trim trailing newline character
		len = (int)strlen(PARA);
		if (len > 0 && PARA[len - 1] == '\n') {
			PARA[len - 1] = '\0';
			len--;
		}
		// Center and print this title line
		printCenteredLine(PARA, content_width);
	}
}


// Function    : printBodyParagraphs
// Purpose     : Read remaining input, split into paragraphs
// 				   and wrap each paragraph
// Input       : content_width
// 				 - width for each line after prefix
// Output      : Wrapped paragraphs, preserving blank-line separator
// Side-effects: Reads line into PARA
// 				 Accumulates text into para_buf,
// 				 Calls wrapParagraph()
// 				 Updating LN
void printBodyParagraphs(int content_width)
{
	char para_buf[MAX_PARAGRAPH_LEN];	// accumulator to one paragraph
	size_t len;							// current length of text in para_buf
	char *buf_ptr;							// next write position
	int input_len;						// length up to newline in PARA


	para_buf[0] = '\0';
	buf_ptr = para_buf;
	len = 0;

	// Read each line until EOF
	while (fgets(PARA, MAX_PARAGRAPH_LEN, stdin)) {
		// Determine length up to newline
		input_len = (int)strcspn(PARA, "\n");
		PARA[input_len] = '\0';

		if (input_len == 0) {
			// Determine length up to newline
			if (len > 0) {
				// Wrap and output accumulated paragraph
				wrapParagraph(content_width, para_buf);
				// Reset accumulator
				buf_ptr = para_buf;
				len = 0;
				*buf_ptr = '\0';
			}
			
			// Output the blank line prefix + newline
			printLinePrefix();
			putchar('\n');

		} else {
			// Non-blank line -> append to paragraph buffer
			if (len > 0) {
				// Separator space between lines
				*buf_ptr++ = ' ';
				len++;
			}

			memcpy(buf_ptr, PARA, input_len);
			buf_ptr += input_len;
			len += input_len;
			*buf_ptr = '\0';
		}
	}
	
	// Wrap leftover paragraph if present
	if (len > 0)
		wrapParagraph(content_width, para_buf);
}


// Function    : wrapParagraph
// Purpose     : Word-wrap a paragraph to fit within content_width
// Input       : content_width 
// 				 - max chars per line after prefix
// 		         paragraph 
// 		         - mutable string containing full paragraph
// Output      : Wrapped lines (each with prefix)
// Side-effects: Modifies paragraph
// 				 Calls printLinePrefix()
// 				 Updating LN
void wrapParagraph(int content_width, char *paragraph)
{
	char line_buf[MAX_PARAGRAPH_LEN] = ""; // buffer for building
										   //   current output line
	int line_len = 0;					   // current length of text in line_buf
	char *token;						   // next word from paragraph
	int wlen;							   // length of the current token

	if (content_width <= 0)
		return;

	// Initialize line buffer
	line_buf[0] = '\0';
	line_len = 0;

	// Tokenize paragraph by spaces into words
	token = strtok(paragraph, " ");
	while (token) {
		wlen = (int)strlen(token);

		if (line_len == 0) {
			// First word in new line
			strcpy(line_buf, token);
			line_len = wlen;
		} else if (line_len + 1 + wlen <= content_width) {
			// Word fits on current line -> append with space
			line_buf[line_len] = ' ';
			memcpy(line_buf + line_len + 1, token, wlen);
			line_len += 1 + wlen;
			line_buf[line_len] = '\0';
		} else {
			// Word doesn't fit -> emit current line
			printLinePrefix();
			puts(line_buf);

			// Start next line with this word
			memcpy(line_buf, token, wlen);
			line_buf[wlen] = '\0';
			line_len = wlen;
		}
		// Next word
		token = strtok(NULL, " ");
	}

	// Print any remaining text in line_buf
	if (line_len > 0) {
		printLinePrefix();
		puts(line_buf);	
	}
}
