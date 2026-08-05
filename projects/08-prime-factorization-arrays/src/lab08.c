// EE231000 Lab08.  GCD and LCM
// 112006265, 蔡定宇
// 2025/04/21

#include <stdio.h>

#define S 20							// Maximum number of prime factors
										//   (array size)

// Function: factorize
// Purpose : Decompose positive integer N into prime factors and exponents
void factorize(int N, int factors[S], int power[S]);

// Function: GCD
// Purpose : Compute prime factorization of GCD(A, B)
void GCD(int Afactors[S], int Apower[S], int Bfactors[S], int Bpower[S],
		 int Cfactors[S], int Cpower[S]);

// Function: LCM
// Purpose : Compute prime factorization of LCM(A, B)
void LCM(int Afactors[S], int Apower[S], int Bfactors[S], int Bpower[S],
		 int Cfactors[S], int Cpower[S]);

// Function: write
// Purpose : Print a factorization and its numeric result
void write(int factors[S], int power[S]);


// Function: main
// Purpose : Read two integers
// 			   factorize, compute and print their GCD and LCM
int main(void)
{
	int first_integer, second_integer; // Input values
									   //   1st integer: A
									   //   2nd integer: B
	int Afactors[S], Apower[S];		   // Primes and exponents for A
	int Bfactors[S], Bpower[S];		   // Primes and exponents for B
	int Cfactors[S], Cpower[S];		   // Primes and exponents for GCD/LCM

	printf("input A: ");			   // Prompt for A and B
	scanf(" %d", &first_integer);
	printf("input B: ");
	scanf(" %d", &second_integer);

	// Factorize A and B
	factorize(first_integer, Afactors, Apower);
	factorize(second_integer, Bfactors, Bpower);

	// Display Factorizations
	printf("  A = ");
	write(Afactors, Apower);
	printf("\n");
	
	printf("  B = ");
	write(Bfactors, Bpower);
	printf("\n");

	// Compute and display GCD
	GCD(Afactors, Apower, Bfactors, Bpower, Cfactors, Cpower);
	printf("  GCD(A, B) = ");
	write(Cfactors, Cpower);
	printf("\n");
	
	// Compute and display LCM
	LCM(Afactors, Apower, Bfactors, Bpower, Cfactors, Cpower);
	printf("  LCM(A, B) = ");
	write(Cfactors, Cpower);
	printf("\n");

	return 0;
}


// Function: factorize
// Purpose : Decompose positive integer N into prime factors and exponents
// Input   : int N (integer > 1 to factorize)
// 			 int factors[S] (output arrays for prime factors) 
// 			 int power[S] (output array for exponents)
// Output  : Populate factors[] and power[] so that
// 			   factors[i]^power[i] == N, ends when factors[k] == 1
// Method  : Remove all factors of 2, then test odd divisors up to sqrt(N)
void factorize(int N, int factors[S], int power[S])
{
	int index;				// Index into factors/power arrays
	int divisor;			// Trial divisor
	int remaining;			// Remaining value to factor

	index = 0;
	remaining = N;

	// Extract factor 2
	if (remaining % 2 == 0) {
		factors[index] = 2;
		power[index] = 0;
		
		while (remaining % 2 == 0) {
			power[index]++;
			remaining /= 2;
		}
		
		index++;
	}

	// Extract odd factors
	for (divisor = 3; divisor * divisor <= remaining; divisor += 2) {
		if (remaining % divisor == 0) {
			factors[index] = divisor;
			power[index] = 0;
			
			while (remaining % divisor == 0) {
				power[index]++;
				remaining /= divisor;
			}
			
			index++;
		}
	}

	// If remainder is prime > 1
	if (remaining > 1) {
		factors[index] = remaining;
		power[index] = 1;
		index++;
	}

	// Sentinel
	factors[index] = 1;
	power[index] = 1;
}


// Function: GCD
// Purpose : Compute prime factor GCD of A and B
// Input   : int Afactors[S]
// 			   factorization of A, ends with 1
// 			 int Apower[S]
// 			   exponents for A's primes
// 			 int Bfactors[S]
// 			   factorization of B, ends with 1
//			 int Bpower[S]
//			   exponents for B's primes
// Output  : int Cfactors[S] 
// 			   factorization of GCD(A, B), ends when Cfactors[k] == 1
// 			 int Cpower[S]
// 			   exponents for GCD's primes
// Method  : Merge A's and B's lists
// 			   taking minimum exponent for common primes
void GCD(int Afactors[S], int Apower[S], int Bfactors[S], int Bpower[S],
		 int Cfactors[S], int Cpower[S])
{
	int index_A, index_B, index_C;		// Indices for A, B and C

	index_A = 0;
	index_B = 0;
	index_C = 0;

	// Merge common primes (minimum exponent)
	while (Afactors[index_A] != 1 && Bfactors[index_B] != 1) {
		if (Afactors[index_A] < Bfactors[index_B])
			index_A++;
		else if (Afactors[index_A] > Bfactors[index_B])
			index_B++;
		else {
			Cfactors[index_C] = Afactors[index_A];
			
			if (Apower[index_A] < Bpower[index_B])
				Cpower[index_C] = Apower[index_A];
			else
				Cpower[index_C] = Bpower[index_B];
			
			index_A++;
			index_B++;
			index_C++;
		}
	}

	// Mark end of GCD factors
	Cfactors[index_C] = 1;
	Cpower[index_C] = 1;
}


// Function: LCM
// Purpose : Compute prime factorization of LCM(A, B)
// Input   : int Afactors[S]
// 			   factorization of A, ends with 1
//			 int Apower[S]
//			   exponents for A's primes
// 		     int Bfactors[S]
// 		       factorization of B, ends with 1
//			 int Bpower[S]
//			   exponents for B's primes
// Output  : int Cfactors[S]
// 	       	   factorization of LCM(A, B), ends when Cfactors[k] == 1
// 			 int Cpower[S]
// 			   exponents for LCM's primes
// Method  : Merge A's and B's lists
// 			   taking maximum exponent across both
void LCM(int Afactors[S], int Apower[S], int Bfactors[S], int Bpower[S],
		 int Cfactors[S], int Cpower[S])
{
	int index_A, index_B, index_C;		// Indices for A, B and C

	index_A = 0;
	index_B = 0;
	index_C = 0;

	// Merge all primes (maximum exponent)
	while (Afactors[index_A] != 1 && Bfactors[index_B] != 1) {
		if (Afactors[index_A] < Bfactors[index_B]) {
			Cfactors[index_C] = Afactors[index_A];
			Cpower[index_C] = Apower[index_A];
			index_A++;
		}
		else if (Afactors[index_A] > Bfactors[index_B]) {
			Cfactors[index_C] = Bfactors[index_B];
			Cpower[index_C] = Bpower[index_B];
			index_B++;
		}
		else {
			Cfactors[index_C] = Afactors[index_A];
			
			if (Apower[index_A] > Bpower[index_B])
				Cpower[index_C] = Apower[index_A];
			else
				Cpower[index_C] = Bpower[index_B];
			index_A++;
			index_B++;
		}

		index_C++;
	}
	
	// Append remaining primes from A
	while (Afactors[index_A] != 1) {
		Cfactors[index_C] = Afactors[index_A];
		Cpower[index_C] = Apower[index_A];
		index_A++;
		index_C++;
	}

	// Append remaining primes from B
	while (Bfactors[index_B] != 1) {
		Cfactors[index_C] = Bfactors[index_B];
		Cpower[index_C] = Bpower[index_B];
		index_B++;
		index_C++;
	}

	// Mark end of LCM factors
	Cfactors[index_C] = 1;
	Cpower[index_C] = 1;
}


// Function   : write
// Purpose    : Print factorization and its numeric result
// Input      : int factors[S], power[S], sentinel terminated arrays
// Side-effect: Prints "p1^e1 * p2^e2 = value"
// Method     : Traverse factors[]
// 				  reconstruct numeric value and print terms
void write(int factors[S], int power[S])
{
	int index, exponent;		// index: position in factors[]
								// exponent: power counter
	unsigned long int product;	// Reconstructed numeric value

	product = 1;

	// Special case: original number = 1
	if (factors[0] == 1) {
		printf("1 = 1");
		return;
	}

	// Print factor^exponent and build value
	for (index = 0; factors[index] != 1; index++) {
		if (index > 0)
			printf(" * ");
		
		printf("%d", factors[index]);
		
		if (power[index] != 1)
			printf("^%d", power[index]);
		
		for (exponent = 0; exponent < power[index]; exponent++)
			product *= (unsigned long int)factors[index];
	}
	
	printf(" = %lu", product);
}
