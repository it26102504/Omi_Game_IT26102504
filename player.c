#include <stdio.h>
#include "player.h"

// Handles Player 1's card selection, validation, and removal of the played card.
Card playHumanCard(Player *player, int cardCount, char ledSuit)
{
    int choice;
    int hasSuit = 0;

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

    printf("Enter card number: ");
    scanf("%d", &choice);

    // Check whether the selected card is valid
    while (choice < 1 || choice > cardCount ||
           (hasSuit && player->hand[choice - 1].suit != ledSuit))
    {
        printf("Invalid choice! Choose another card: ");
        scanf("%d", &choice);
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
