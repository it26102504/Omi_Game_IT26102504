#include <stdio.h>
#include <stdlib.h>
#include "player.h"

// Handles Player 1's card selection, validation, and removal of the played card.
Card playHumanCard(Player *player, int cardCount, char ledSuit)
{
    int choice;
    int hasSuit = 0;
    int ch;

    // Check whether Player 1 has the led suit
    for (int i = 0; i < cardCount; i++)
    {
        if (player->hand[i].suit == ledSuit)
        {
            hasSuit = 1;
        }
    }

    // Display available cards
    printf("\nPlayer 1, choose a card:\n");
    displayCards(player->hand, cardCount);
    
    while (1)
    {   
        printf("Enter card number: ");

        // Check whether the user enters a number
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Please enter a number: ");

            // Clear the incorrect input
            while (ch = getchar() != '\n')
            {
                // Remove the remaining characters
            }

            continue;
        }

        // Check whether the card number is within the valid range
        if (choice < 1 || choice > cardCount)
        {
            printf("Invalid choice! Choose a number between 1 and %d: ", cardCount);
            continue;
        }

        // Check whether the player follows the led suit
        if (hasSuit && player->hand[choice - 1].suit != ledSuit)
        {
            printf("You must follow the led suit! Choose another card: ");
            continue;
        }

        // Stop asking when the card selection is valid
        break;
    }
     
    // Store the selected card
    Card playedCard = player->hand[choice - 1];

    // Remove the played card from the hand
    for (int i = choice - 1; i < cardCount - 1; i++)
    {
        player->hand[i] = player->hand[i + 1];
    }

    // Display the played card
    printf("\nYou played:\n");
    displayCards(&playedCard, 1);

    return playedCard;
}
