// EE231000 Lab01. Unit Conversion
// 112006265, 蔡定宇
// Date: 2025/02/24

// Reads an integer in Km per hour and converts that to Miles per hour
 
#include<stdio.h>

int main(void)
{
	int input_speed_kmh = 0; 			      // initialize input
	int output_speed_mph = 0; 			      // initialize output
	
	printf("Input speed in Km/H: ");		      // asks for prompt
	scanf(" %d", &input_speed_kmh);			      // stores user input
	
	output_speed_mph = input_speed_kmh / 1.609344 + 0.5;  // converts unit

	printf("Speed in US Customary Units: %d  MPH\n",
	        output_speed_mph);			      // prints out output

	return 0;
	
}
