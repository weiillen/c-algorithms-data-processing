// EE231000 Lab04. Pythagorean Triples
// 112006265, 蔡定宇
// Date: 2025/03/17

// Finds all Pythagorean Triples such that a <= b <= c <= N, a^2 + b^2 = c^2

#include <stdio.h>
// For sqrt() function
#include <math.h>

// Constants
// Upper bound for a, b, c
#define N 30000

int main(void)
{
// Variable Declarations
// Pythagorean triple values
	int a, b, c ;
// To store computed c^2
	int c_squared;
// Count number of valid triples
	int triple_count = 0;
// Operations
// Possible values of 'a'
	for (a = 1; a * a <= N * N / 2; a++) {
// Possible values of 'b'
		for ( b = a; a * a + b * b <= N * N; b++) {
// Compute c^2 as sum of a^2 and b^2
			c_squared = a * a + b * b;
// Compute c as square root of c_squared
			c = sqrt(c_squared);
// In this layer only if c^2 is a perfect square is the triple valid
			if (c * c == c_squared) {
// Increment number of triples when there's a valid triple
				triple_count++;
// Print found triple
				printf("Pythagorean Triple #%d is "
				       "(%d, %d, %d)\n",
				       triple_count, a, b, c);
			}
		} 
	}
// Final output
// Total number of Pythagorean triples found
	printf("Total number of Pythagorean triples found is %d\n",
               triple_count);
	
	return 0;
}
