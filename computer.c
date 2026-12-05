#include <stdio.h>
#include <stdlib.h>
#include "computer.h"

// Checks whether a card can beat the current winning card
int canBeatCard(Card card, Card winningCard, char trumpSuit)
{
    if (card.suit == trumpSuit &&
        winningCard.suit != trumpSuit)
    {
        return 1;
    }
    else if (card.suit == winningCard.suit &&
             card.rank > winningCard.rank)
    {
        return 1;
    }

    return 0;
}

// Selects and plays a card using team-based strategy
Card playComputerCard(Player *player, int cardCount, char ledSuit, char trumpSuit,Card playedCards[], int playerOrder[], int cardsPlayed) 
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

    // If the computer is leading, choose the highest card
if (cardsPlayed == 0)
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
else
{
    // Find the current winning card
    int winningPosition = 0;

    for (int i = 1; i < cardsPlayed; i++)
    {
        if (canBeatCard(playedCards[i],
                        playedCards[winningPosition],
                        trumpSuit))
        {
            winningPosition = i;
        }
    }

    Card winningCard = playedCards[winningPosition];
    int winningPlayer = playerOrder[winningPosition];
    int computerPlayer = player->playerNo - 1;

    // Check whether the partner is winning
    int partnerWinning = 0;

    if ((computerPlayer == 0 || computerPlayer == 2) &&
        (winningPlayer == 0 || winningPlayer == 2))
    {
        partnerWinning = 1;
    }
    else if ((computerPlayer == 1 || computerPlayer == 3) &&
             (winningPlayer == 1 || winningPlayer == 3))
    {
        partnerWinning = 1;
    }

    int foundCard = 0;

    // If partner is winning, avoid beating the partner
    if (partnerWinning)
    {
        for (int i = 0; i < validCount; i++)
        {
            int currentIndex = validCards[i];

            if (!canBeatCard(player->hand[currentIndex],
                             winningCard, trumpSuit))
            {
                if (!foundCard ||
                    player->hand[currentIndex].rank <
                    player->hand[chosenIndex].rank)
                {
                    chosenIndex = currentIndex;
                    foundCard = 1;
                }
            }
        }
    }
    else
    {
        // If an opponent is winning, try to beat the opponent
        for (int i = 0; i < validCount; i++)
        {
            int currentIndex = validCards[i];

            if (canBeatCard(player->hand[currentIndex],
                            winningCard, trumpSuit))
            {
                if (!foundCard ||
                    player->hand[currentIndex].rank <
                    player->hand[chosenIndex].rank)
                {
                    chosenIndex = currentIndex;
                    foundCard = 1;
                }
            }
        }
    }

    // If no suitable card was found, choose the lowest card
    if (!foundCard)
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
