#include "trick.h"

// Finds the winner of a trick
int determineTrickWinner(Card playedCards[], int playerOrder[],
                         char trumpSuit)
{
    // Get the suit of the first card played
    char ledSuit = playedCards[0].suit;

    // Assume the first player is the winner
    int winner = 0;

    // Check the remaining three cards
    for (int i = 1; i < 4; i++)
    {
        // Check whether the current card is a trump card
        if (playedCards[i].suit == trumpSuit)
        {
            // Trump beats a non-trump card
            if (playedCards[winner].suit != trumpSuit)
            {
                winner = i;
            }
            // Compare ranks if both cards are trump
            else if (playedCards[i].rank > playedCards[winner].rank)
            {
                winner = i;
            }
        }
        // Check whether the current card belongs to the led suit
        else if (playedCards[i].suit == ledSuit &&
                 playedCards[winner].suit != trumpSuit)
        {
            // Compare ranks of cards in the led suit
            if (playedCards[i].rank > playedCards[winner].rank)
            {
                winner = i;
            }
        }
    }

    // Return the actual player number index
    return playerOrder[winner];
}
