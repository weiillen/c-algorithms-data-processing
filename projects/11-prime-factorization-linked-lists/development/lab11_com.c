// EE231000 Lab11. Linked Lists
// 112006265, 蔡定宇
// 2025/05/12

#include <stdio.h>
#include <stdlib.h>

// Node type for storing one prime factor and its exponent
typedef struct factor {
    int prime;              // prime factor
    int power;              // its exponent
    struct factor *next;    // next node in list
} FACTOR;


// Function: appendFactor
// Purpose : Allocate a new FACTOR node with given prime and power,
//           and append it to the linked list identified by head/tail.
// Input   : head  - address of pointer to first node (updated if list empty)
//           tail  - address of pointer to last node (updated to new node)
//           prime - prime factor to store
//           power - exponent of prime
// Output  : list pointed to by *head and *tail is extended by one node
// Return  : (void)
void appendFactor(FACTOR **head, FACTOR **tail,
                  int prime, int power)
{
    FACTOR *n; // new node

    n = malloc(sizeof *n);
    if (!n) {
        exit(1);
    }

    // initialize fields
    n->prime = prime;
    n->power = power;
    n->next  = NULL;

    // append to list
    if (!*head) {
        *head = *tail = n;
    } else {
        (*tail)->next = n;
        *tail = n;
    }
}


// Function: factorize
// Purpose : Break integer N into its prime factors with exponents
// Input   : N    - integer to factorize (>1)
// Output  : head - pointer to head of heap‐allocated list of FACTOR nodes
// Return  : FACTOR* (head of list; NULL if N==1)
// Notes   : List is sorted by increasing prime
FACTOR *factorize(int N)
{
    FACTOR *head = NULL;  // head of list
    FACTOR *tail = NULL;  // tail of list
    int remaining = N;    // quotient remaining after divisions
    int divisor;          // trial divisor
    int count;            // exponent counter

    // test divisors from 2 up to sqrt(remaining)
    for (divisor = 2; divisor * divisor <= remaining; divisor++) {
        if (remaining % divisor == 0) {
            count = 0;
            while (remaining % divisor == 0) {
                remaining /= divisor;
                count++;
            }
            appendFactor(&head, &tail, divisor, count);
        }
    }

    // if remainder is prime >1, append as exponent 1
    if (remaining > 1) {
        appendFactor(&head, &tail, remaining, 1);
    }

    return head;
}


// Function: GCD
// Purpose : Compute prime factorization of GCD(A, B)
// Input   : A, B - heads of sorted FACTOR lists (by prime)
// Output  : head - head of new heap list for GCD result
// Return  : FACTOR* (head of result list; NULL if GCD=1)
FACTOR *GCD(FACTOR *A, FACTOR *B)
{
    FACTOR *head = NULL;  // head of result
    FACTOR *tail = NULL;  // tail for appending

    // merge common primes, taking minimum exponent
    while (A && B) {
        if (A->prime < B->prime) {
            A = A->next;
        }
        else if (A->prime > B->prime) {
            B = B->next;
        }
        else {
            // primes match
            if (A->power < B->power)
                appendFactor(&head, &tail, A->prime, A->power);
            else
                appendFactor(&head, &tail, A->prime, B->power);
            A = A->next;
            B = B->next;
        }
    }

    return head;
}


// Function: LCM
// Purpose : Compute prime factorization of LCM(A, B)
// Input   : A, B - heads of sorted FACTOR lists (by prime)
// Output  : head - head of new heap list for LCM result
// Return  : FACTOR* (head of result list)
FACTOR *LCM(FACTOR *A, FACTOR *B)
{
    FACTOR *head = NULL;  // head of result
    FACTOR *tail = NULL;  // tail for appending

    // merge all primes, taking maximum exponent
    while (A && B) {
        if (A->prime < B->prime) {
            appendFactor(&head, &tail, A->prime, A->power);
            A = A->next;
        }
        else if (A->prime > B->prime) {
            appendFactor(&head, &tail, B->prime, B->power);
            B = B->next;
        }
        else {
            // primes match
            if (A->power > B->power)
                appendFactor(&head, &tail, A->prime, A->power);
            else
                appendFactor(&head, &tail, A->prime, B->power);
            A = A->next;
            B = B->next;
        }
    }

    // append any remaining primes
    while (A) {
        appendFactor(&head, &tail, A->prime, A->power);
        A = A->next;
    }
    while (B) {
        appendFactor(&head, &tail, B->prime, B->power);
        B = B->next;
    }

    return head;
}


// Function: write
// Purpose : Print a factorization and reconstruct numeric result
// Input   : A    - head of FACTOR list
// Output  : Prints "p1^e1 * p2^e2 * ... = value"
// Return  : (void)
void write(FACTOR *A)
{
    unsigned long product = 1;
    FACTOR *p;

    // special case: 1
    if (!A) {
        printf("1 = 1");
        return;
    }

    // print each factor^power, accumulate product
    for (p = A; p; p = p->next) {
        if (p != A) printf(" * ");
        printf("%d", p->prime);
        if (p->power != 1) printf("^%d", p->power);
        for (int i = 0; i < p->power; i++)
            product *= p->prime;
    }

    // print reconstructed value
    printf(" = %lu", product);
}


// Function: freeList
// Purpose : Free all nodes in a FACTOR list
// Input   : head - pointer to first node
// Output  : All allocated nodes are deallocated
// Return  : (void)
void freeList(FACTOR *head)
{
    FACTOR *temp;
    while (head) {
        temp = head->next;
        free(head);
        head = temp;
    }
}


// Function: main
// Purpose : Read two integers from command line, factorize them,
//           compute and print their GCD and LCM in prime form
// Input   : argc - argument count
//           argv - array of argument strings
// Output  : Prints A, B, GCD, and LCM prime factorizations
// Return  : 0 on success, exits(1) on malloc failure
int main(int argc, char *argv[])
{
    FACTOR *fA, *fB, *fGCD, *fLCM;
    int A = atoi(argv[1]);  // first integer
    int B = atoi(argv[2]);  // second integer

    // factorize inputs
    fA = factorize(A);
    fB = factorize(B);

    // display A
    printf("A = ");
    write(fA);
    printf("\n");

    // display B
    printf("B = ");
    write(fB);
    printf("\n");

    // compute and display GCD
    fGCD = GCD(fA, fB);
    printf("GCD = ");
    write(fGCD);
    printf("\n");

    // compute and display LCM
    fLCM = LCM(fA, fB);
    printf("LCM = ");
    write(fLCM);
    printf("\n");

    // clean up
    freeList(fA);
    freeList(fB);
    freeList(fGCD);
    freeList(fLCM);

    return 0;
}
