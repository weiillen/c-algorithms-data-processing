// EE231000 Lab03. Roman Numerals
// 112006265，蔡定宇
// Date: 2025/03/10

// Reads an integer then prints out the Roman numerals with the same value 

#include <stdio.h>

int main(void)
{
	int decimal_input = 0;				 // Input variable
	int thousands = 0;				 // Thousands place digit
	int hundreds = 0;			 	 // Hundreds place digit
	int tens = 0;				 	 // Tens place digit
	int ones = 0;				 	 // Ones place digit

	printf("Input an integer between 1 and 3000: "); // Prompts for user input
	scanf("%d", &decimal_input);			 // Stores user input

	thousands = decimal_input / 1000;	 	 // Extract thousands digit
	hundreds = (decimal_input % 1000) / 100; 	 // Extract hundreds digit
	tens = (decimal_input % 100) / 10;	 	 // Extract tens digit
	ones = decimal_input % 10;	 	 	 // Extract ones digit

	switch (thousands) {			 	 // Handles 1,000 to 3,000
	    case 3: printf("MMM");  break;		 // 3,000 in Roman numerals
	    case 2: printf("MM");   break;		 // 2,000 in Roman numerals
	    case 1: printf("M");    break;		 // 1,000 in Roman numerals    
	}

	switch (hundreds) {			  	 // Handles 100 to 900
	    case 9: printf("CM");   break;		 // 900 
	    case 8: printf("DCCC"); break;		 // 800 
	    case 7: printf("DCC");  break;		 // 700 
	    case 6: printf("DC");   break;		 // 600 
	    case 5: printf("D");    break;	  	 // 500 
	    case 4: printf("CD");   break;		 // 400 
	    case 3: printf("CCC");  break;		 // 300 
	    case 2: printf("CC");   break;		 // 200
	    case 1: printf("C");    break;		 // 100
	}

	switch (tens) {			 		 // Handles 10 to 90
	    case 9: printf("XC");   break;		 // 90 
	    case 8: printf("LXXX"); break;		 // 80 
	    case 7: printf("LXX");  break;		 // 70 
	    case 6: printf("LX");   break;		 // 60 
	    case 5: printf("L");    break;		 // 50 
	    case 4: printf("XL");   break;		 // 40 
	    case 3: printf("XXX");  break;		 // 30
	    case 2: printf("XX");   break;		 // 20 
	    case 1: printf("X");    break;		 // 10
	}

	switch (ones) {			 		 // Handles 1 to 9
	    case 9: printf("IX");   break;		 // 9
	    case 8: printf("VIII"); break;		 // 8
	    case 7: printf("VII");  break;		 // 7
	    case 6: printf("VI");   break;		 // 6 
	    case 5: printf("V");    break;		 // 5 
	    case 4: printf("IV");   break;		 // 4
	    case 3: printf("III");  break;		 // 3
	    case 2: printf("II");   break;		 // 2 
	    case 1: printf("I");    break;	 	 // 1 
	}

	printf("\n");					 // End of Roman numerals

	return 0;
}	
