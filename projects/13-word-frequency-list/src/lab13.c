// EE231000 Lab13. Word List
// 112006265, 蔡定宇
// 2025/05/30

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Macro  : IS_ALNUM(ch)
// Purpose: Provide alphanumeric check
// Input  : ch - an int representing a character
// Output : non-zero if ch is alphanumeric
#define IS_ALNUM(ch) (((ch) >= '0' && (ch) <= '9') || \
					  ((ch) >= 'A' && (ch) <= 'Z') || \
					  ((ch) >= 'a' && (ch) <= 'z'))

// Macro  : IS_WORD_CHAR(ch)
// Purpose: Permit words to contain internal apostrophes or hyphens
// Input  : ch - an int representing a character
// Output : non-zero if ch is alphanumeric, apostrophe, or hyphen
#define IS_WORD_CHAR(ch) (IS_ALNUM(ch) || \
					  	  (ch) == '\'' || \
					      (ch) == '-')

// Macro  : TO_LOWER(ch)
// Purpose: Converts uppercase letter to lowercase
// Input  : ch - an int representing a character
// Output : lowercase equivalent if ch is 'A'..'Z'
#define TO_LOWER(ch) (((ch) >= 'A' && (ch) <= 'Z') \
					  ? ((ch) - 'A' + 'a')		   \
					  : (ch))


// Linked list for storing unique words and their counts
typedef struct sWORD {
	char *spelling;	// the word spelling
	int count;		// number of times the word has been used
	struct sWORD *next;
} WORD;


// Function: insert
// Purpose : Maintain sorted list of unique words with occurrences counts
WORD *insert(WORD *list, char *wd);


int main(void)
{
	WORD *head = NULL;	// head of word-count list
	int c;				// current character from input
	int len = 0;		// length of accumulated buffer
	char buf[200];		// buffer for building a word
	int start;			// index of first alphanumeric char in buf
	int end;			// index of last alphanumeric char in buf

	// Read input and build words
	while ((c = getchar()) != EOF) {
		if (IS_WORD_CHAR(c)) {
			// Accumulate valid word characters (lowercased)
			if (len < ((int)(sizeof(buf))) - 1)
				buf[len++] = TO_LOWER(c);
		}
		else {
			// Word boundary reached: process buffered chars
			if (len > 0) {
				start = 0;
				end = len - 1;
				// Strip leading non-alphanumeric
				while (start <= end && !IS_ALNUM(buf[start]))
					start++;
				// Strip trailing non-alphanumeric
				while (end >= start && !IS_ALNUM(buf[end]))
					end--;
				if (end >= start) {
					buf[end + 1] = '\0';
					head = insert(head, buf + start);
				}
				len = 0;	// reset for next word
			}
		}
	}

	// Handle final word if no boundary at EOF
	if (len > 0) {
		start = 0;
		end = len - 1;
		while (start <= end && !IS_ALNUM(buf[start]))
			start++;
		while (end >= start && !IS_ALNUM(buf[end]))
			end--;
		if (end >= start) {
			buf[end + 1] = '\0';
			head = insert(head, buf + start);
		}
	}

	// Print word counts
	while (head) {
		printf("%d %s\n", head->count, head->spelling);
		head = head->next;
	}

	return 0;
}


// Function: insert
// Purpose : Maintain sorted list of unique words with occurrences counts
// Input   : list - pointer to head of WORD list (may be NULL)
// 		     wd   - null-terminated string of the word to insert
// Output  : returns pointer to head of updated list
WORD *insert(WORD *list, char *wd)
{
	WORD *p = list;		// current node for traversal
	WORD *prev = NULL;	// previous node
	WORD *new; 			// new node

	// Traverse until correct insertion point or existing word found
	while (p && strcmp(p->spelling, wd) < 0) {
		prev = p;
		p = p->next;
	}
	// If word already exists, increment count and return
	if (p && strcmp(p->spelling, wd) == 0) {
		p->count++;
		return list;
	}

	// Word not found: create new node
	new = malloc(sizeof(*new));
	// Allocate and copy the word's spelling
	new->spelling = malloc(strlen(wd) + 1);
	strcpy(new->spelling, wd);
	new->count = 1;		// first occurrence
	new->next = p;		// insertion at head

	// Splice new node into list
	if (prev)
		prev->next = new;
	else
		list = new;

	return list;
}

