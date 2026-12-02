#include<stdio.h>
#include<stdlib.h>
#include <time.h>
#include "card.h"
#include "game.h"
#include "player.h"
#include "computer.h"

int main(void)
{
    Card deck[DECK_SIZE];

    srand(time(NULL));

    createDeck(deck);
    shuffleDeck(deck);

    Player players[PLAYER_COUNT];

    displayWelcome();

    displayTeams();

    // Display deal number
    printf("\n------------------------------\n");
    printf("          DEAL NO. 1\n");
    printf("------------------------------\n");

    // Deal first 4 cards to players
    dealFirstFourCards(deck, players);

    // Display your first 4 cards
    printf("\nYour first 4 cards:\n");
    displayCards(players[0].hand, 4);

    // Select trump
    char trumpSuit = selectTrump();

    //Deal remaining 4 cards to players
    dealRemainingFourCards(deck, players);

    // Display all 8 cards
    printf("\nYour 8 cards:\n");
    displayCards(players[0].hand, HAND_SIZE);

    // Store the number of remaining cards for each player
    int cardsRemaining[PLAYER_COUNT] =
    {                                                                         HAND_SIZE,
        HAND_SIZE,
        HAND_SIZE,
        HAND_SIZE
    };

    // Play 8 rounds of trick
    for (int trick = 0; trick < HAND_SIZE; trick++)
    {

     // Display trick number
     printf("\n------------------------------\n");
     printf("          TRICK NO. %d\n", trick + 1);
     printf("------------------------------\n");

    // Store the suit of the first card played
        char ledSuit = '\0';

        // Each player plays one card
        for (int i = 0; i < PLAYER_COUNT; i++)
        {
            Card playedCard;

            if (i == 0)
            {
                // Human player plays a card
                playedCard = playHumanCard(&players[0],cardsRemaining[0],ledSuit
                );
            }
            else
            {
                // Computer player plays a card
                playedCard = playComputerCard(&players[i], cardsRemaining[i],ledSuit,trumpSuit );
            }

            // Set the led suit using the first player's card
            if (i == 0)
            {
                ledSuit = playedCard.suit;
            }

            // Decrease the player's remaining card count
            cardsRemaining[i]--;
        }
    }

    return 0;
}



