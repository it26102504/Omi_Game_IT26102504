#include<stdio.h>
#include<stdlib.h>
#include <time.h>
#include "card.h"
#include "game.h"
#include "player.h"
#include "computer.h"
#include "trick.h"

int main(void)
{
    srand(time(NULL));

    Card deck[DECK_SIZE];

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
    {  
        HAND_SIZE,
        HAND_SIZE,
        HAND_SIZE,
        HAND_SIZE
    };

     // Set Player 1 as the first player
    int startingPlayer = 0;

    // Play 8 rounds of trick
    for (int trick = 0; trick < HAND_SIZE; trick++)
    {

     // Display trick number
     printf("\n------------------------------\n");
     printf("          TRICK NO. %d\n", trick + 1);
     printf("------------------------------\n");

     // Store cards played in the trick
        Card playedCards[PLAYER_COUNT];

     // Store the order of players
        int playerOrder[PLAYER_COUNT];

    // Store the suit of the first card played
        char ledSuit = '\0';

        // Each player plays one card
        for (int i = 0; i < PLAYER_COUNT; i++)
        {  
            // Find the current player
            int currentPlayer = (startingPlayer + i) % PLAYER_COUNT;

            Card playedCard;

            if (currentPlayer == 0)
            {
                // Human player plays a card
                playedCard = playHumanCard(&players[currentPlayer], cardsRemaining[currentPlayer],ledSuit );
            }
            else
            {
                // Computer player plays a card
                playedCard = playComputerCard(&players[currentPlayer],cardsRemaining[currentPlayer],ledSuit,trumpSuit);
            }

	    // Store the played card
            playedCards[i] = playedCard;

            // Store the player's position
            playerOrder[i] = currentPlayer;

            // Set the led suit using the first player's card
            if (i == 0)
            {
                ledSuit = playedCard.suit;
            }

            // Decrease the player's remaining card count
            cardsRemaining[currentPlayer]--;
        }
    // Find the winner of the trick
        int trickWinner = determineTrickWinner(
            playedCards,
            playerOrder,
            trumpSuit
        );

        // Display the trick winner
        printf("\nTrick %d Winner: Player %d\n",
               trick + 1, trickWinner + 1);

        // Winner starts the next trick
        startingPlayer = trickWinner;
    }

    printf("\nAll 8 tricks have been completed!\n");

    return 0;
}



