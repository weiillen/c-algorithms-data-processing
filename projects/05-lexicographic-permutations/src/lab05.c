// EE231000 Lab05. Permutations
// 112006265, 蔡定宇
// 2025/03/24

// Program that generates all possible permutations given the set of N letters
// via Pandita algorithm

#include <stdio.h>
// Constant
// Number of characters in permutation
#define N 7

int main(void)
{
	// Declarations
	// Stores characters to permute
	char A[N] = {'A', 'B', 'C', 'D', 'E', 'F', 'G'};
	// Loop counter for general use
	int i;
	// Counts number of permutations
	int count = 1;
	// Total number of permutations
	int total;
	// Used in permutation steps to find and swap positions
	int j, k;
	// Used for swapping elements
	int temp;
	// Indicate that all possible permutations are complete (0 = false, 1 = true)
	int done = 0;

	// Main permutation loop
	do{
		// Output: Current permutation
		printf("permutation #%d:", count);
		for (i = 0; i < N; i++) {
			// Print each character in current permutation
			printf(" %c", A[i]);
		}
		printf("\n");
		// Increment permutation counter
		count++;

		// Step 1: find largest index 'j', A[j] < A[j + 1]
		// Start from second to last element
		j = N - 2;
		while (j >= 0 && !(A[j] < A[j + 1])) {
			// Move left until 'j' is found
			j--;
		}
		// No more permutations possible
		if (j < 0) {
			done = 1;
		} else {
			// Step 2: find largest index 'k', A[j] < A[k]
			// Start from last element
			k = N - 1;
			while (!(A[j] < A[k])) {
				// move left until 'k' is found
				k--;
			}

			// Step 3: swap A[j] with A[k]
			temp = A[j];
			A[j] = A[k];
			A[k] = temp;

			// Step 4: reverse sequence from 
			// A[j + 1] to (including) last element A[N - 1]
			i = j + 1;
			k = N - 1;
			while (i < k) {
				// swap A[j + 1] and A[N - 1]
				temp = A[i];
				A[i] = A[k];
				A[k] = temp;
				// Move indices toward center
				i++;
				k--; 
			}
		}
	} while (!done);
	// Final output: total number of permutations
	total = count - 1;
	printf(" Total number of permutations is %d\n", total);
	return 0;
}
