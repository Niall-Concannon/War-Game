#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CARDS 13
#define MAX_PLAYERS 4
#define MIN_PLAYERS 2
#define NUM_ROUNDS 13
#define FILE_NAME "saveFile.txt"

// Card Values
#define TWO 2
#define THREE 3
#define FOUR 4
#define FIVE 5
#define SIX 6
#define SEVEN 7
#define EIGHT 8
#define NINE 9
#define TEN 10
#define JACK 11
#define QUEEN 12
#define KING 13
#define ACE 14

void initializeDeck(int deck[MAX_CARDS])
{
    int values[] = { TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE }; // Card values array
    for (int i = 0; i < MAX_CARDS; i++)
    {
        deck[i] = values[i]; // Add card values to deck
    }
} // End initializeDeck

void shuffleDeck(int deck[MAX_CARDS])
{
    for (int i = MAX_CARDS - 1; i > 0; i--)
    {
        int j = rand() % (i + 1); // Randomize the deck
        int temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
} // End shuffleDeck

void printDeck(int deck[MAX_CARDS])
{
    const char* cardNames[] = { "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A" }; // Card names
    for (int i = 0; i < MAX_CARDS; i++)
    {
        if (deck[i] != -1)
        {
            printf("%s ", cardNames[deck[i] - 2]);
        }
    }
    printf("\n");
} // End printDeck

int cardValueFromString(const char* cardStr)
{
    if (strcmp(cardStr, "2") == 0)
        return 2;
    if (strcmp(cardStr, "3") == 0)
        return 3;
    if (strcmp(cardStr, "4") == 0)
        return 4;
    if (strcmp(cardStr, "5") == 0)
        return 5;
    if (strcmp(cardStr, "6") == 0)
        return 6;
    if (strcmp(cardStr, "7") == 0)
        return 7;
    if (strcmp(cardStr, "8") == 0)
        return 8;
    if (strcmp(cardStr, "9") == 0)
        return 9;
    if (strcmp(cardStr, "10") == 0)
        return 10;
    if (strcmp(cardStr, "J") == 0)
        return JACK;
    if (strcmp(cardStr, "Q") == 0)
        return QUEEN;
    if (strcmp(cardStr, "K") == 0)
        return KING;
    if (strcmp(cardStr, "A") == 0)
        return ACE;
    return -1;  // Invalid input
} //End cardValueFromString

// Player choosing a card
int playerChoice(int deck[MAX_CARDS])
{
    // Variables
    char choiceStr[3];
    int choice, validChoice = 0;

    printf("Choose a card from your deck (2-10, J, Q, K, A): ");
    while (!validChoice)
    {
        scanf("%s", choiceStr);
        choice = cardValueFromString(choiceStr); // Convert input to card value
        validChoice = 0;

        // Check if card is in the deck
        if (choice != -1)
        {
            for (int i = 0; i < MAX_CARDS; i++)
            {
                if (deck[i] == choice)
                {
                    validChoice = 1; // Card is valid
                    break;
                }
            }
        }

        if (!validChoice)
        {
            printf("\n--- Card Not Found ---\n"); // Card not valid
        }
    }

    return choice; // Return chosen card value
} // End playerChoice

void removeCard(int deck[MAX_CARDS], int card)
{
    for (int i = 0; i < MAX_CARDS; i++)
    {
        if (deck[i] == card)
        {
            deck[i] = -1; // Mark the card as removed
            break;
        }
    }
} // End removeCard

void displayScores(int points[MAX_PLAYERS], int numPlayers)
{
    printf("\n--- Current Scores ---\n");
    for (int i = 0; i < numPlayers; i++)
    {
        printf("Player %d: %d points\n", i + 1, points[i]);
    }
} // End displayScores

void playRound(int decks[MAX_PLAYERS][MAX_CARDS], int numPlayers, int points[MAX_PLAYERS], int* rolloverPoints, int round)
{
    // Variables
    int roundCards[MAX_PLAYERS];
    int maxCard = -1;
    int winner = -1;
    int totalPoints = 0;
    int tie = 0;

    printf("\n--- Round Start ---\n");

    // Play a card
    for (int i = 0; i < numPlayers; i++)
    {
        printf("\nPlayer %d's deck: ", i + 1);
        printDeck(decks[i]);
        roundCards[i] = playerChoice(decks[i]); // Player selects card
        removeCard(decks[i], roundCards[i]);
        totalPoints += roundCards[i]; // Add card value to total points
    }

    // Find the highest card
    maxCard = roundCards[0];
    for (int i = 1; i < numPlayers; i++)
    {
        if (roundCards[i] > maxCard)
        {
            maxCard = roundCards[i]; // Update max card if a higher one is found
        }
    }

    // Check for the highest unique card
    int highestUniqueCard = -1;
    int highestUniqueCount = 0;
    for (int i = 0; i < numPlayers; i++)
    {
        if (roundCards[i] == maxCard)
        {
            highestUniqueCount++; // Count how many times the max card appeared
        }
    }

    // Find the highest unique card (card that only appears once)
    if (highestUniqueCount == 1)
    {
        // There is a unique highest card, so no need to check for a tie
        for (int i = 0; i < numPlayers; i++)
        {
            if (roundCards[i] == maxCard)
            {
                winner = i; // Set winner to player with max card
                break;
            }
        }
    }
    else
    {
        // If no unique highest card, check the highest card value among all players
        // that is unique (not repeated)
        for (int i = 0; i < numPlayers; i++)
        {
            if (roundCards[i] > highestUniqueCard)
            {
                // Check if this card is unique
                int cardCount = 0;
                for (int j = 0; j < numPlayers; j++)
                {
                    if (roundCards[j] == roundCards[i])
                    {
                        cardCount++;
                    }
                }
                // If card is unique, assign it as the highest unique card
                if (cardCount == 1)
                {
                    highestUniqueCard = roundCards[i];
                    winner = i;
                }
            }
        }
    }

    // If there's a winner based on unique card, award the points
    if (winner != -1)
    {
        points[winner] += totalPoints + *rolloverPoints; // Add rollover points to winner's score
        printf("Player %d wins this round and gets %d points!\n", winner + 1, totalPoints + *rolloverPoints);
        *rolloverPoints = 0; // Reset rollover points after awarding
    }
    else
    {
        // If there's no winner with unique cards, it's a tie
        *rolloverPoints += totalPoints; // Add total points to rollover points for next round
        printf("\n--- It's a Tie ---\n");
    }

    displayScores(points, numPlayers);
} // End playRound

void saveGame(int decks[MAX_PLAYERS][MAX_CARDS], int numPlayers, int points[MAX_PLAYERS], int round, int rolloverPoints, const char* filename)
{
    FILE* file = fopen(filename, "w");
    if (file == NULL)
    {
        printf("\n--- Error Saving ---\n");
        return;
    }

    // Save all variables

    fprintf(file, "%d\n", numPlayers); // Number of Players

    // Save the player decks
    for (int i = 0; i < numPlayers; i++)
    {
        for (int j = 0; j < MAX_CARDS; j++)
        {
            fprintf(file, "%d ", decks[i][j]);
        }
        fprintf(file, "\n");
    }

    for (int i = 0; i < numPlayers; i++)
    {
        fprintf(file, "%d ", points[i]); // Points
    }
    fprintf(file, "\n");

    fprintf(file, "%d\n", round); // Round
    fprintf(file, "%d\n", rolloverPoints); // Rollover

    fclose(file);
    printf("\n--- Game Saved ---\n");
} // End saveGame

int loadGame(int decks[MAX_PLAYERS][MAX_CARDS], int* numPlayers, int points[MAX_PLAYERS], int* round, int* rolloverPoints, const char* filename)
{
    FILE* file = fopen(filename, "r");
    if (file == NULL)
    {
        return 0; // No save file
    }

    // Read the number of players
    if (fscanf(file, "%d", numPlayers) != 1)
    {
        fclose(file);
        return 0; // Error
    }

    // Read the player decks
    for (int i = 0; i < *numPlayers; i++)
    {
        for (int j = 0; j < MAX_CARDS; j++)
        {
            if (fscanf(file, "%d", &decks[i][j]) != 1)
            {
                fclose(file);
                return 0; // Error
            }
        }
    }

    // Read the player points
    for (int i = 0; i < *numPlayers; i++)
    {
        if (fscanf(file, "%d", &points[i]) != 1)
        {
            fclose(file);
            return 0; // Error
        }
    }

    // Read the round and rollover points
    if (fscanf(file, "%d", round) != 1 || fscanf(file, "%d", rolloverPoints) != 1)
    {
        fclose(file);
        return 0; // Error
    }

    fclose(file);
    return 1; // Loaded game
} // End loadGame

// Main game loop
void main()
{
    // Variables
    srand(time(NULL));
    int option = 0;
    int numPlayers = 0;
    int decks[MAX_PLAYERS][MAX_CARDS];
    int points[MAX_PLAYERS] = { 0 };
    int round = 0;
    int rolloverPoints = 0;

    do
    {
        // Main menu
        printf("Enter 1 - Start New Game\n");
        printf("Enter 2 - Load Game\n");
        printf("Enter 3 - Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &option);

        if (option == 1) // Start new game
        {
            // Reset scores
            for (int i = 0; i < MAX_PLAYERS; i++)
            {
                points[i] = 0;
            }

            numPlayers = 0;

            // Get number of players
            printf("Enter Number of Players (2-4): ");
            while (numPlayers < 2 || numPlayers > 4)
            {
                scanf("%d", &numPlayers);
                if (numPlayers >= MIN_PLAYERS && numPlayers <= MAX_PLAYERS)
                    break;
                else
                    printf("Invalid number of players. Enter a number between 2 and 4: ");
            }

            for (int i = 0; i < numPlayers; i++)
            {
                initializeDeck(decks[i]); // Create decks
                shuffleDeck(decks[i]); // Shuffle decks
            }

            // Start first round
            printf("\n---- Round %d ----\n", round + 1);
            playRound(decks, numPlayers, points, &rolloverPoints, round);
            round++;

            while (round < NUM_ROUNDS) // Find num round
            {
                int loadedGameOption = 0;

                // Options menu
                printf("\nChoose an Option:\n");
                printf("1. Start Next Round\n");
                printf("2. Save Game\n");
                printf("3. Output Game Status\n");
                printf("4. Exit Without Saving\n");
                printf("Enter your Choice: ");
                scanf("%d", &loadedGameOption);

                switch (loadedGameOption)
                {
                    case 1:  // Start next round
                        printf("\n---- Round %d ----\n", round + 1);
                        playRound(decks, numPlayers, points, &rolloverPoints, round);
                        round++;
                        break;

                    case 2:  // Save game
                        saveGame(decks, numPlayers, points, round, rolloverPoints, FILE_NAME);
                        break;

                    case 3:  // Output game status
                        printf("\n--- Outputting Game Status ---\n");
                        displayScores(points, numPlayers);
                        break;

                    case 4:  // Exit without saving
                        printf("\n--- Exiting Without Saving ---\n");
                        break;

                    default: // Incorrect value
                        printf("\n--- Please Enter a Correct Value ---\n");
                        break;
                }

                // User exits
                if (loadedGameOption == 4)
                {
                    break;
                }
            }
        } // End if option 1
        else if (option == 2) // Load game
        {
            if (loadGame(decks, &numPlayers, points, &round, &rolloverPoints, FILE_NAME)) // Load previous game
            {
                printf("--- Save Game Loaded ---\n");

                while (round < NUM_ROUNDS)
                {
                    int loadedGameOption = 0;

                    // Options menu
                    printf("\nChoose an Option:\n");
                    printf("1. Start Next Round\n");
                    printf("2. Save Game\n");
                    printf("3. Output Game Status\n");
                    printf("4. Exit Without Saving\n");
                    printf("Enter your Choice: ");
                    scanf("%d", &loadedGameOption);

                    switch (loadedGameOption)
                    {
                        case 1:  // Start next round
                            printf("\n---- Round %d ----\n", round + 1);
                            playRound(decks, numPlayers, points, &rolloverPoints, round);
                            round++;
                            break;

                        case 2:  // Save game
                            saveGame(decks, numPlayers, points, round, rolloverPoints, FILE_NAME);
                            break;

                        case 3:  // Output game status
                            printf("\n--- Outputting Game Status ---\n");
                            displayScores(points, numPlayers);
                            break;

                        case 4:  // Exit without saving
                            printf("\n--- Exiting Without Saving ---\n");
                            break;

                        default: // Incorrect value
                            printf("\n--- Please Enter a Correct Value ---\n");
                            break;
                    }

                    // User exits
                    if (loadedGameOption == 4)
                    {
                        break;
                    }
                }
            } // End if loadGame
            else
            {
                printf("--- No Save Game Found ---\n"); // No saved game
            }
        } // End else if option 2
        else if (option == 3) // Exit
        {
            printf("\n--- Exiting the Game ---\n");
        }
        else
        {
            printf("\n--- Invalid Input ---\n");
        }
    } while (option != 3); // End do while
} // End main