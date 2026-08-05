// EE231000 Lab06. Blackjack probabilities
// 112006265, 蔡定宇
// Date: 2025/03/31

// Finds the probabilities of each Blackjack hands, from 4 points to 21 points



// -----------------------Libraries----------------------------------
#include <stdio.h>
// To use rand()
#include <stdlib.h>
// ------------------------------------------------------------------



// ------------------------Constants---------------------------------
// Total number of experiments
#define EXPERIMENTS 100000
// ------------------------------------------------------------------



// ------------------ Function prototypes----------------------------
int drawCard(void);
// ------------------------------------------------------------------



// -------------------Main function----------------------------------
int main(void)
{
	// Target sum of points to reach (4 to 21)
	int target;
	// Table header
	printf(" Points  Probability  #Cards        \n");


	// Loop over all target points
	for (target = 4; target <= 21; target++) {
		// Counts successful experiments
		int success_count = 0;
		// Total number of cards drawn in successful experiments
		long total_cards_in_success = 0;
		// Experiment counter
		int i;

		// Repeat experiments
		for (i = 0; i < EXPERIMENTS; i++) {
			// Current sum of card values
			int sum = 0;
			// Counts how many cards drawn in current experiment
			int card_count = 0;
			// Tracks Aces as 11
			int ace_eleven_count = 0;
			// Counter for initial 2 cards
			int j;

			// Draw initial 2 cards
			for (j = 0; j < 2; j++) {
				int value = drawCard();

				if (value == 11) ace_eleven_count++;
				sum += value;
				card_count++;
			}

			// Continue drawing if sum is less than target
			while (sum < target) {
				int value = drawCard();

				if (value == 11) ace_eleven_count++;
				sum += value;
				card_count++;

				// Downgrade Ace(11) to 1 if total >  21
				while (sum > 21 && ace_eleven_count > 0) {
					sum -= 10;
					ace_eleven_count--;
				} 

			}

			// Check if exactly hit the target
			if (sum == target) {
				success_count++;
				total_cards_in_success += card_count;
			}

		}


		{
			// Compute probability and average number of cards
			double probability = (double) success_count
					   / EXPERIMENTS * 100;
			double average_cards;

			if (success_count > 0)
				average_cards = (double) total_cards_in_success
					      / success_count;
			else
				average_cards = 0.0;
		

			// Output results
			printf("%4d     ", target);
			printf("%7.2f%%      ", probability);
			printf("%4.2f         \n", average_cards);
		}


	}


	return 0;
}

// -------------------------------------------------------------------



// -----------------------Functions----------------------------
// ============================================================
// Name: drawCard()
// Purpose: Draws a random card
// Parameters: void
// Returns: a Blackjack card value 
// 	    (2-10, 10 for J/Q/K, 11 for Ace (may be downgraded later))
int drawCard(void)
{
	// Raw card number (1 to 13)
	int k = rand() % 13 + 1;
	
	if (k == 1) {
		// Always return 11 for Ace
		return 11;
	} else if (k >= 11 && k <= 13) {
		// J, Q, K
		return 10;
	} else {
		// 2 ~ 10
		return k;
	}
}
// ===========================================================
