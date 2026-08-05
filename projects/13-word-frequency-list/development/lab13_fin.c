#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define IS_ALNUM(ch)  (              \
    isalnum((unsigned char)(ch))      \
)
#define IS_WORD_CHAR(ch) (            \
    IS_ALNUM(ch)         ||           \
    (ch) == '\''         ||           \
    (ch) == '-'                       \
)
#define TO_LOWER(ch) (               \
    isupper((unsigned char)(ch))      \
      ? (ch) - 'A' + 'a'              \
      : (ch)                          \
)

typedef struct sWORD {
    char *spelling;       /* the word spelling */
    int count;            /* number of occurrences */
    struct sWORD *next;
} WORD;

/* Insert word wd into list, or bump count if already present.
   Maintains lexicographical order. */
WORD *insert(WORD *list, const char *wd) {
    WORD *p = list, *prev = NULL;

    /* search for wd in list */
    while (p && strcmp(p->spelling, wd) < 0) {
        prev = p;
        p = p->next;
    }
    if (p && strcmp(p->spelling, wd) == 0) {
        p->count++;
        return list;
    }

    /* not found → create new node */
    WORD *new = malloc(sizeof *new);
    if (!new) { perror("malloc"); exit(EXIT_FAILURE); }
    new->spelling = strdup(wd);
    if (!new->spelling) { perror("strdup"); exit(EXIT_FAILURE); }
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
    char buf[128];
    int len = 0;

    while ((c = getchar()) != EOF) {
        if (IS_WORD_CHAR(c)) {
            /* start or continue a word (guard against overflow) */
            if (len < (int)sizeof(buf) - 1)
                buf[len++] = TO_LOWER(c);
        } else {
            /* word boundary; process any accumulated word */
            if (len > 0) {
                /* trim leading/trailing apostrophes or hyphens */
                int start = 0, end = len - 1;
                while (start <= end && !IS_ALNUM(buf[start])) start++;
                while (end >= start && !IS_ALNUM(buf[end])) end--;
                if (end >= start) {
                    buf[end + 1] = '\0';
                    head = insert(head, buf + start);
                }
                len = 0;
            }
        }
    }
    /* final word */
    if (len > 0) {
        int start = 0, end = len - 1;
        while (start <= end && !IS_ALNUM(buf[start])) start++;
        while (end >= start && !IS_ALNUM(buf[end])) end--;
        if (end >= start) {
            buf[end + 1] = '\0';
            head = insert(head, buf + start);
        }
    }

    /* print word list */
    for (; head; head = head->next)
        printf("%d %s\n", head->count, head->spelling);

    return 0;
}
