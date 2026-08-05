// EE231000 Lab11. Linked Lists
// 112006265, 蔡定宇
// 2025/05/12


#include <stdio.h>
#include <stdlib.h>


// Node type for storing one pri me factor and its exponent
typedef struct factor {
	int prime;				// prime factor
	int power;				// its exponent
	struct factor *next;	// next node in list
} FACTOR;


// Function: appendFactor
// Purpose : Allocate a new FACTOR node with given prime and power,
// 			 as well as append it to the linked list identified by head/tail
void appendFactor(FACTOR **head, FACTOR **tail, int prime, int power);

// Function: factorize
// Purpose : Break integer N into its prime factors and their exponents
FACTOR *factorize(int N);

// Function: GCD
// Purpose : Compute prime factorization of GCD(FACTOR *A, FACTOR *B)
FACTOR *GCD(FACTOR *A, FACTOR *B);

// Function: LCM
// Purpose : Compute prime factorization of LCM(FACTOR *A, FACTOR *B)
FACTOR *LCM(FACTOR *A, FACTOR *B);

// Function: write
// Purpose : Print factorization and reconstruct numeric result
void write(FACTOR *A);

// Function: freeList
// Purpose : Free all nodes in a FACTOR list
void freeList(FACTOR *head);


int main(int argc, char *argv[])
{
	FACTOR *fA;		// pointer to FACTOR list for A
	FACTOR *fB;		// pointer to FACTOR list for B
	FACTOR *fGCD;	// pointer to FACTOR list for GCD	
	FACTOR *fLCM;	// pointer to FACTOR list for LCM
	int A, B;		// input values

	// parse inputs
	A = atoi(argv[1]);
	B = atoi(argv[2]);

	// factorize A and B
	fA = factorize(A);
	fB = factorize(B);

	// Display Factorizations
	printf("A = ");
	write(fA);
	printf("\n");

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

	// cleanup
	freeList(fA);
	freeList(fB);
	freeList(fGCD);
	freeList(fLCM);

	return 0;
}


// Function: appendFactor
// Purpose : Allocate a new FACTOR node with given prime and power,
// 			 as well as append it to the linked list identified by head/tail
// Input   : head  - address of automatic pointer to first node
// 					 updated if list empty
// 			 tail  - address of automatic pointer to last node
// 					 updated to new node
// 			 prime - prime factor to store
// 			 power - exponent of prime
void appendFactor(FACTOR **head, FACTOR **tail, int prime, int power)
{
	FACTOR *n; 				// new node

	n = malloc(sizeof (*n)); 
	if (!n)
		exit(EXIT_FAILURE);

	// initialize fields
	n->prime = prime;
	n->power = power;
	n->next = NULL;

	// append to list
	if (! (*head)) {
		*head = n;
		*tail = n;
	} else {
		(*tail)->next = n;
		*tail = n;
	}
}


// Function: factorize
// Purpose : Break integer N into its prime factors with exponents
// Input   : N    - integer to factorize (>1)
// Output  : head - pointer to head of heap-allocated list of FACTOR nodes
FACTOR *factorize(int N)
{
	FACTOR *head;		 // head of list
	FACTOR *tail;		 // tail of list
	int remaining;	 	 // quotient remaining after divisions
	int divisor;		 // potential factor
	int count;			 // exponent counter

	head = NULL;
	tail = NULL;
	remaining = N;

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

	// if remainder is prime > 1, append as exponent 1
	if (remaining > 1)
		appendFactor(&head, &tail, remaining, 1);

	return head;
}


// Function: GCD
// Purpose : Compute prime factorization of GCD(FACTOR *A, FACTOR *B)
// Input   : A, B - heads of sorted FACTOR lists
// Output  : head - head of new heap list for GCD result
FACTOR *GCD(FACTOR *A, FACTOR *B)
{
	FACTOR *head;	// head of GCD result list
	FACTOR *tail;	// tail for appending nodes in GCD result list

	head = NULL;
	tail = NULL;

	// merge common primes (minimum exponent)
	while (A && B) {
		if (A->prime < B->prime) {
			A = A->next;
		}
		else if (A->prime > B->prime) {
			B = B->next;
		}
		else {
			// primes match
			if (A->power < B->power) {
				appendFactor(&head, &tail, A->prime, A->power);
			} else {	
				appendFactor(&head, &tail, A->prime, B->power);
			}

			A = A->next;
			B = B->next;
		}
	}

	return head;
}


// Function: LCM
// Purpose : Compute prime factorization of LCM(FACTOR *A, FACTOR *B)
// Input   : A, B - heads of sorted FACTOR lists
// Output  : head - head of new heap list for LCM result
FACTOR *LCM(FACTOR *A, FACTOR *B)
{
	FACTOR *head;	// head of LCM result list
	FACTOR *tail;	// tail for appending nodes in LCM result list

	head = NULL;
	tail = NULL;

	// merge all primes (maximum exponent)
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
			if (A->power > B->power) {
				appendFactor(&head, &tail, A->prime, A->power);
			} else {	
				appendFactor(&head, &tail, A->prime, B->power);
			}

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
// Purpose : Print factorization and reconstruct numeric result
// Input   : A    - head of FACTOR list
// Output  : Prints "p1^e2 * p2^2 * ... = value"
void write(FACTOR *A)
{
	int i;				   // exponent loop counter
	unsigned long product; // reconstructed numeric value
	FACTOR *p;			   // traversal pointer, to step through linked list
	
	product = 1;

	// special case: 1
	if (!A) {
		printf("1 = 1");
		return;
	}

	// print each factor^exponent and build value
	for (p = A; p != NULL; p = p->next) {
		if (p != A)
			printf(" * ");
		
		printf("%d", p->prime);
		
		if (p->power != 1)
			printf("^%d", p->power);
		
		for (i = 0; i < p->power; i++)
			product *= p->prime;
	}

	printf(" = %lu", product);
}


// Function: freeList
// Purpose : Free all nodes in a FACTOR list
// Input   : head    - pointer to first node
void freeList(FACTOR *head)
{
	FACTOR *temp;	// to hold next node

	while (head) {
		temp = head->next;
		free(head);
		head = temp;
	}
}

