// EE231000 Lab02 Grouping Digits
// 112006265, 蔡定宇
// Date: 2025/03/03

// Seperates digits into group of 3 and inserts "," between groups

#include <stdio.h>

int main(void)
{
	int joined_digit;		            // Initialize joined input

	printf("Input a positive integer N "
	       "(1000000000 < N < 2140000000): ");  // Prompts for input	

	scanf(" %d", &joined_digit); 	            // Stores joined input digit

	printf("N: %d,",
	       (joined_digit / 1000000000) % 1000); // Prints billionth group
	printf("%3.3d,",
	       (joined_digit / 1000000) % 1000);    // Prints millionth group
	printf("%3.3d,",
	       (joined_digit / 1000) % 1000);       // Prints thousandth group
	printf("%3.3d\n",
	        joined_digit % 1000); 	    	    // Prints hundredth group

	return 0;						
}
