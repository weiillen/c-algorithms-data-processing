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

/* Duplicate a string using malloc */
static char *str_dup(const char *s) {
    char *p = malloc(strlen(s) + 1);
    if (p) {
        strcpy(p, s);
    }
    return p;
}

/* Insert word wd into list, or bump count if already present.
   Maintains lexicographical order. */
static WORD *insert(WORD *list, const char *wd) {
    WORD *p = list, *prev = NULL;
    int cmp;

    while (p != NULL) {
        cmp = strcmp(p->spelling, wd);
        if (cmp == 0) {
            /* already in list */
            p->count++;
            return list;
        }
        if (cmp > 0) {
            /* should insert before p */
            break;
        }
        prev = p;
        p = p->next;
    }

    /* create new node */
    {
        WORD *new = malloc(sizeof *new);
        if (new == NULL) {
            fprintf(stderr, "Memory allocation error\n");
            exit(EXIT_FAILURE);
        }
        new->spelling = str_dup(wd);
        if (new->spelling == NULL) {
            fprintf(stderr, "Memory allocation error\n");
            exit(EXIT_FAILURE);
        }
        new->count = 1;
        new->next = p;
        if (prev == NULL) {
            /* insert at head */
            list = new;
        } else {
            prev->next = new;
        }
    }
    return list;
}

int main(void) {
    int ch;
    int in_word = 0;
    char buf[100];
    int len = 0;
    WORD *list = NULL;

    /* read characters until EOF */
    while ((ch = getchar()) != EOF) {
        if (!in_word) {
            /* looking for start of word */
            if (IS_ALNUM(ch)) {
                in_word = 1;
                buf[0] = TO_LOWER(ch);
                len = 1;
            }
            /* else skip */
        } else {
            /* in_word == 1: accumulating */
            if (IS_ALNUM(ch)) {
                if (len < (int)sizeof buf - 1) {
                    buf[len++] = TO_LOWER(ch);
                }
            } else if (ch == '\'' || ch == '-') {
                /* possible interior char; peek next */
                int nxt = getchar();
                if (IS_ALNUM(nxt)) {
                    if (len < (int)sizeof buf - 2) {
                        buf[len++] = ch;
                        buf[len++] = TO_LOWER(nxt);
                    }
                } else {
                    /* not part of word, push back */
                    ungetc(nxt, stdin);
                    /* end of word */
                    buf[len] = '\0';
                    list = insert(list, buf);
                    in_word = 0;
                }
            } else {
                /* end of word */
                buf[len] = '\0';
                list = insert(list, buf);
                in_word = 0;
            }
        }
    }
    /* if file ends in a word, insert it */
    if (in_word && len > 0) {
        buf[len] = '\0';
        list = insert(list, buf);
    }

    /* print word list */
    {
        WORD *p;
        for (p = list; p != NULL; p = p->next) {
            printf("%d %s\n", p->count, p->spelling);
        }
    }

    return 0;
}
