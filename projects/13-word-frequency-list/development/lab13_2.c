// EE231000 Lab13. Word List
// ID, Name
// Date:

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IS_ALNUM(ch)  (              \
    ((ch) >= '0' && (ch) <= '9')  || \
    ((ch) >= 'A' && (ch) <= 'Z')  || \
    ((ch) >= 'a' && (ch) <= 'z')     \
)

#define TO_LOWER(ch) (               \
    ((ch) >= 'A' && (ch) <= 'Z')     \
      ? ((ch) - 'A' + 'a')           \
      : (ch)                         \
)

typedef struct sWORD {
    char *spelling;       /* the word spelling */
    int count;            /* number of occurrences */
    struct sWORD *next;
} WORD;

/* Insert word wd into list, or bump count if already present.
   Maintains lexicographical order. */
WORD *insert(WORD *list, char *wd) {
    WORD *p = list, *prev = NULL;

    /* search for wd in list */
    while (p != NULL && strcmp(p->spelling, wd) < 0) {
        prev = p;
        p = p->next;
    }
    if (p != NULL && strcmp(p->spelling, wd) == 0) {
        p->count++;
        return list;
    }

    /* not found → create new node */
    {
        WORD *new = malloc(sizeof *new);
        if (!new) {
            fprintf(stderr, "Memory error\n");
            exit(EXIT_FAILURE);
        }
        new->spelling = malloc(strlen(wd) + 1);
        if (!new->spelling) {
            fprintf(stderr, "Memory error\n");
            exit(EXIT_FAILURE);
        }
        strcpy(new->spelling, wd);
        new->count = 1;
        new->next = p;
        if (prev == NULL)
            list = new;
        else
            prev->next = new;
    }
    return list;
}

int main(void) {
    WORD *head = NULL;
    int c;
    char buf[128];
    int len = 0;

    while ((c = getchar()) != EOF) {
        if (IS_ALNUM(c)) {
            /* start or continue a word (guard against overflow) */
            if (len < (int)sizeof(buf) - 1)
                buf[len++] = TO_LOWER(c);
        } else if ((c == '\'' || c == '-') && len > 0) {
            /* allow internal apostrophe or hyphen (guard against overflow) */
            if (len < (int)sizeof(buf) - 1)
                buf[len++] = c;
        } else {
            /* word boundary */
            if (len > 0) {
                /* trim any trailing apostrophe or hyphen */
                while (len > 0 && (buf[len-1] == '\'' || buf[len-1] == '-'))
                    len--;
                /* only insert if non-empty */
                if (len > 0) {
                    buf[len] = '\0';
                    head = insert(head, buf);
                }
                len = 0;
            }
        }
    }

    /* last word if file doesn't end with non-word */
    if (len > 0) {
        while (len > 0 && (buf[len-1] == '\'' || buf[len-1] == '-'))
            len--;
        if (len > 0) {
            buf[len] = '\0';
            head = insert(head, buf);
        }
    }

    /* print word list */
    for (; head != NULL; head = head->next) {
        printf("%d %s\n", head->count, head->spelling);
    }

    return 0;
}
