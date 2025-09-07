#define _CRT_SECURE_NO_WARNINGS

// includes
#include <stdio.h>
#include <stdbool.h>

// defines
#define MAX_CARDS 13
#define MAX_PLAYERS 4
#define MIN_PLAYERS 2

// structs
struct deck
{
	int two;
	int three;
	int four;
	int five;
	int six;
	int seven;
	int eight;
	int nine;
	int ten;
	int jack;
	int queen;
	int king;
	int ace;

};

// methods
void main()
{
	// variables
	int numPlayers = 0;
	int decks[MAX_PLAYERS][MAX_CARDS];
	int values[] = { 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14 };
	bool gamePlayed = false;

	if (gamePlayed)
	{
		
	}
	else
	{
		do
		{
			printf("Number of Players (Between 2-4):");
			scanf("%d", &numPlayers);

		} while (numPlayers < MIN_PLAYERS || numPlayers > MAX_PLAYERS);

		printf("Giving out cards");

		for (int i = 0; i < numPlayers; i++)
		{
			for (int j = 0; j < MAX_CARDS; j++)
			{
				decks[i][j] = values[j];
			}
		}

		for (int i = 0; i < numPlayers; i++)
		{
			printf("\nPlayer %d's deck: ", i + 1);
			for (int j = 0; j < MAX_CARDS; j++)
			{
				printf("%d ", decks[i][j]);
			}
			printf("\n");
		}
		
	}
} //main