#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* “Alphanumeric” test without ctype.h */
#define IS_ALNUM(ch)  (              \
    ((ch) >= '0' && (ch) <= '9')  || \
    ((ch) >= 'A' && (ch) <= 'Z')  || \
    ((ch) >= 'a' && (ch) <= 'z')     \
)

/* Now allow apostrophes or hyphens *inside* a word too */
#define IS_WORD_CHAR(ch) ( \
    IS_ALNUM(ch) ||        \
    (ch) == '\'' ||        \
    (ch) == '-'            \
)

/* Lower-case conversion without ctype.h */
#define TO_LOWER(ch) (           \
    ((ch) >= 'A' && (ch) <= 'Z') \
      ? ((ch) - 'A' + 'a')       \
      : (ch)                     \
)

typedef struct sWORD {
    char *spelling;       /* the word spelling */
    int count;            /* number of occurrences */
    struct sWORD *next;
} WORD;

/* Insert wd into sorted list (or bump count if already there) */
WORD *insert(WORD *list, const char *wd) {
    WORD *p = list;
    WORD *prev = NULL;

    while (p && strcmp(p->spelling, wd) < 0) {
        prev = p;
        p = p->next;
    }
    if (p && strcmp(p->spelling, wd) == 0) {
        p->count++;
        return list;
    }

    /* Create new node */
    WORD *new = malloc(sizeof *new);
    if (!new) { 
        perror("malloc"); exit(EXIT_FAILURE); 
    }

    new->spelling = malloc(strlen(wd) + 1);
    if (!new->spelling) { 
        perror("malloc"); exit(EXIT_FAILURE);
    }
    
    strcpy(new->spelling, wd);
    new->count = 1;
    new->next = p;
    if (prev)
        prev->next = new;
    else
        list = new;

    return list;
}

int main(void) {
    WORD *head = NULL;
    int c;
    int len = 0;
    char buf[128];

    while ((c = getchar()) != EOF) {
        if (IS_WORD_CHAR(c)) {
            /* accumulate word chars */
            if (len < (int)sizeof(buf) - 1)
                buf[len++] = TO_LOWER(c);
        } else {
            /* word boundary: process buf[0..len-1] */
            if (len > 0) {
                int start = 0, end = len - 1;
                /* skip leading non-alnum (' or -) */
                while (start <= end && !IS_ALNUM(buf[start]))
                    start++;
                /* skip trailing non-alnum */
                while (end >= start && !IS_ALNUM(buf[end]))
                    end--;
                if (end >= start) {
                    buf[end + 1] = '\0';
                    head = insert(head, buf + start);
                }
                len = 0;
            }
        }
    }

    /* final word if file didn’t end in a boundary */
    if (len > 0) {
        int start = 0, end = len - 1;
        while (start <= end && !IS_ALNUM(buf[start]))
            start++;
        while (end >= start && !IS_ALNUM(buf[end]))
            end--;
        if (end >= start) {
            buf[end + 1] = '\0';
            head = insert(head, buf + start);
        }
    }

    /* print the word counts */
    while (head) {
        printf("%d %s\n", head->count, head->spelling);
        head = head->next;
    }

    return 0;
}
