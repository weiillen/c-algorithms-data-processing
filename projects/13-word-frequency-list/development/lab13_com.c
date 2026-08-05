#include <stdio.h> 
#include <stdlib.h> 
#include <string.h> 

// Macro  : IS_ALNUM(ch)
// Input  :  ch - an int representing a character
// Output : non-zero if ch is alphanumeric; zero otherwise
// Purpose: Provide alphanumeric check
#define IS_ALNUM(ch)  (              \
    ((ch) >= '0' && (ch) <= '9')  || \
    ((ch) >= 'A' && (ch) <= 'Z')  || \
    ((ch) >= 'a' && (ch) <= 'z')     \
)

// Macro  : IS_WORD_CHAR(ch)
// Input  :  ch - an int representing a character
// Output : non-zero if ch is alphanumeric, apostrophe, or hyphen
// Purpose: Permit words to contain internal apostrophes or hyphens.
#define IS_WORD_CHAR(ch) ( \
    IS_ALNUM(ch)      ||   \
    (ch) == '\''      ||   \
    (ch) == '-'            \
)

// Macro  : TO_LOWER(ch)
// Input  :  ch - an int representing a character
// Output : lowercase equivalent if ch is 'A'..'Z'
// Purpose: Converts uppercase letter to lowercase
#define TO_LOWER(ch) (           \
    ((ch) >= 'A' && (ch) <= 'Z') \
      ? ((ch) - 'A' + 'a')       \
      : (ch)                     \
)

// #define TO_LOWER(ch) (((ch) >= 'A' && (ch) <= 'Z') \
//                       ? ((ch) - 'A' + 'a')         \
//                       : (ch))

// Linked-list node structure for storing unique words and their counts
typedef struct sWORD {
    char *spelling;       // dynamically-allocated word string
    int count;            // number of occurrences
    struct sWORD *next;   // pointer to next node in sorted list
} WORD;

// Function: insert
// Input   :  list - pointer to head of WORD list (may be NULL)
//            wd   - null-terminated string of the word to insert
// Output  : returns pointer to head of updated list
// Purpose : Maintain sorted list of unique words with occurrence counts.
WORD *insert(WORD *list, const char *wd) {
    WORD *p = list;    // current node for traversal
    WORD *prev = NULL; // previous node (for splicing)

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

    WORD *new = malloc(sizeof *new);
    // Allocate and copy the word spelling
    new->spelling = malloc(strlen(wd) + 1);
    strcpy(new->spelling, wd);
    new->count    = 1;   // first occurrence
    new->next     = p;   // link before p

    // Splice new node into list
    if (prev)
        prev->next = new;  // middle or end insertion
    else
        list = new;        // insertion at head

    return list;
}


int main(void) {
    WORD *head = NULL;     // head of word-count list
    int   c;               // current character from input
    int   len = 0;         // length of accumulated buffer
    char  buf[128];        // buffer for building a word
    int start;             // index of first alphanumeric char in buf
    int end;               // index of last  alphanumeric char in buf

    // Read input aind build words
    while ((c = getchar()) != EOF) {
        if (IS_WORD_CHAR(c)) {
            // Accumulate valid word characters (lowercased)
            if (len < (int)sizeof buf - 1)
                buf[len++] = TO_LOWER(c);
        } else {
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
                len = 0;  // reset for next word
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
