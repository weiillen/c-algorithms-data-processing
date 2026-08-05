// EE231000 Lab07 Matrix Determinant
// 112006265, 蔡定宇
// 2025/04/14

#include <stdio.h>

// Constants
#if !defined(N)
#define N 3				    // Matrix dimensions
#endif


// Function: Pandita
// Purpose : Updates permutation P[] to the next lexicographical order
// 	       and returns the sign of that permutation
// Input   : int P[N] (contains the current permutation)
// Output  : P updated to next permutation
// Returns : +1 (EVEN) if parity is even
// 	     -1 (ODD) if odd 
//	      0 if P was the last permutation
// Method  : Uses Pandita's algorithm with sign tracking via toggling
int Pandita(int P[N]);

// Function: Det
// Purpose : Compute the determinant of matrix a[N][N] using 
// 	       the Leibniz formula with permutations
// Input   : double a[N][N] (input matrix size of N * N)
// Returns : double (the determinant value)
// Method  : Each permutation P, compute sign * product of a[i][P[i]]
// 	       using Pandita() to generate each P and it's sign
double Det(double a[N][N]);


// Function: main
// Purpose : Input matrix, print matrix and determinant
int main(void)
{
	double A[N][N];			    // Input matrix
	int i, j;			    // Loop counters
					    //   for row and column
	// Input matrix
	for (i = 0; i < N; i++) {
		for (j = 0; j < N; j++) {
			scanf(" %lf", &A[i][j]);
		}
	}
	// Print matrix
	printf("Matrix A is\n");
	for (i = 0; i < N; i++) {
		printf("  ");
		for (j = 0; j < N; j++) {
			printf(" %lg", A[i][j]);
		}
		printf("\n");
	}
	// Print determinant
	printf("det(A) = %lg\n", Det(A));

	return 0;
}


int Pandita(int P[N])
{
	static int sign = 1;		    // Persistent parity: +1 for even
					    //                    -1 for odd
	int i, j;			    // i: ascent index, j: swap index 
	int temp;			    // Temporary variable for swapping


	// Step 1: Find largest index i such that P[i] < P[i + 1]
	i = N - 2;
	while (i >= 0 && P[i] >= P[i + 1])
		i--;
	// Last permutation
	if (i < 0) 
		return 0;		    // No more permutations


	// Step 2: Find largest j such that P[j] > P[i]
	j = N - 1;
	while (P[j] <= P[i])
		j--;


	// Step 3: Swap P[i] and P[j], 1 swap flips sign
	temp = P[i];
	P[i] = P[j];
	P[j] = temp;
	sign *= -1;			    // One swap toggles parity


	// Step 4: Reverse the suffix starting at P[i + 1] to P[N - 1]
	j = N - 1;
	i = i + 1;
	while (i < j) {
		temp = P[i];
		P[i] = P[j];
		P[j] = temp;
		sign *= -1;		    // Each swap during reversal
					    //   toggles parity
		i++;
		j--;
	}
	// Return updated parity of the new permutation
	return sign;
}


double Det(double a[N][N])
{
	int P[N];			    // Current Permutation of 
					    //   column indices
	int k;				    // General loop variable
	int sign;			    // Current parity: 
					    //   +1 for even 
					    //   -1 for odd
	double sum;			    // Accumulated for
					    //   total determinant
	double prod;			    // Product of a[i][P[i]] 
					    //   for current permutation
	
	// Initialize to identity permutation
	for (k = 0; k < N; k++)
		P[k] = k;

	sign = 1;			    // Start with EVEN permutation
	sum = 0.0;			    // Accumulator initialized

	// Loop through all permutations
	do {
		prod = 1.0;		    // Reset product
		for (k = 0; k < N; k++)
			prod *= a[k][P[k]]; // Multiply elements 
					    //   along permutation
		sum += sign * prod;	    // Add signed product to total
	} while ((sign = Pandita(P)) != 0); // Get next permutation and sign

	return sum;			    // Return final determinant
} 
