#ifndef GAME_H
#define GAME_H

#include "card.h"

#define PLAYER_COUNT 4
#define HAND_SIZE 8

// Structure to store player information
typedef struct
{
    int playerNo; // Store the player's number
    Card hand[HAND_SIZE]; // Store the player's 8 cards

} Player;

// Display the welcome message
void displayWelcome(void);

// Display the teams and players
void displayTeams(void);

// Give first 4 cards to each player
void dealFirstFourCards(Card deck[], Player players[]);

// Give remaining 4 cards to each player
void dealRemainingFourCards(Card deck[], Player players[]);

// Trump selection
char selectTrump(void);

#endif
