#include <stdio.h>
#include <stdlib.h>
#include "computer.h"

Card playComputerCard(Player *player, int cardCount, char ledSuit)
{
    int validCards[HAND_SIZE];
    int validCount = 0;
    int hasLedSuit = 0;

    // Check whether the computer has the led suit
    for (int i = 0; i < cardCount && !hasLedSuit; i++)
    {
        if (player->hand[i].suit == ledSuit)
        {
            hasLedSuit = 1;
        }
    }

    // Find the cards the computer is allowed to play
    for (int i = 0; i < cardCount; i++)
    {
        if (!hasLedSuit || player->hand[i].suit == ledSuit)
        {
            validCards[validCount] = i;
            validCount++;
        }
    }

    // Randomly select one valid card
    int randomIndex = rand() % validCount;
    int chosenIndex = validCards[randomIndex];

    // Store the selected card
    Card playedCard = player->hand[chosenIndex];

    // Remove the played card from the computer's hand
    for (int i = chosenIndex; i < cardCount - 1; i++)
    {
        player->hand[i] = player->hand[i + 1];
    }

    // Display the computer's played card
    printf("\nPlayer %d played:\n", player->playerNo);
    displayCards(&playedCard, 1);

    return playedCard;
}
