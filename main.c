#include<stdio.h>
#include<stdlib.h>
#include <time.h>
#include "card.h"
#include "game.h"
#include "player.h"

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

    // Display trick number
     printf("\n------------------------------\n");
     printf("          TRICK NO. 1\n");
     printf("------------------------------\n");

     int humanCardsRemaining = HAND_SIZE;

    Card playedCard = playHumanCard(&players[0], humanCardsRemaining, '\0');

    humanCardsRemaining--;

    return 0;

}



