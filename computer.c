#include <stdio.h>
#include <stdlib.h>
#include "computer.h"

Card playComputerCard(Player *player, int cardCount, char ledSuit, char trumpSuit) 
{
    int validCards[HAND_SIZE];
    int validCount = 0;
    int hasLedSuit = 0;
    int chosenIndex = 0;

    // Check whether the computer has the led suit
    for (int i = 0; i < cardCount && !hasLedSuit; i++)
    {
        if (player->hand[i].suit == ledSuit)
        {
            hasLedSuit = 1;
        }
    }

   // Find cards the computer is allowed to play
    for (int i = 0; i < cardCount; i++)
    {
        if (ledSuit == '\0')
        {
            validCards[validCount] = i;
            validCount++;
        }
        else if (hasLedSuit)
        {
            if (player->hand[i].suit == ledSuit)
            {
                validCards[validCount] = i;
                validCount++;
            }
        }
        else
        {
            validCards[validCount] = i;
            validCount++;
        }
    }

    // Choose the first valid card as the starting choice
    chosenIndex = validCards[0];

    // If leading, choose the highest card
    if (ledSuit == '\0')
    {
        for (int i = 1; i < validCount; i++)
        {
            int currentIndex = validCards[i];

            if (player->hand[currentIndex].rank >
                player->hand[chosenIndex].rank)
            {
                chosenIndex = currentIndex;
            }
        }
    }
    // If following suit, choose the highest card of that suit
    else if (hasLedSuit)
    {
        for (int i = 1; i < validCount; i++)
        {
            int currentIndex = validCards[i];

            if (player->hand[currentIndex].rank >
                player->hand[chosenIndex].rank)
            {
                chosenIndex = currentIndex;
            }
        }
    }
    // If unable to follow suit, try to play a trump card
    else
    {
        int hasTrump = 0;

        for (int i = 0; i < validCount; i++)
        {
            int currentIndex = validCards[i];

            if (player->hand[currentIndex].suit == trumpSuit)
            {
                if (!hasTrump)
                {
                    chosenIndex = currentIndex;
                    hasTrump = 1;
                }
                else if (player->hand[currentIndex].rank <
                         player->hand[chosenIndex].rank)
                {
                    chosenIndex = currentIndex;
                }
            }
        }

        // If no trump card is available, choose the lowest card
        if (!hasTrump)
        {
            for (int i = 1; i < validCount; i++)
            {
                int currentIndex = validCards[i];

                if (player->hand[currentIndex].rank <
                    player->hand[chosenIndex].rank)
                {
                    chosenIndex = currentIndex;
                }
            }
        }
    }

   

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
