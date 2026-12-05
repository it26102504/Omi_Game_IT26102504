#include <stdio.h>
#include <string.h>
#include "partner.h"

// Converts a card rank into its name
const char *partnerGetRankName(int rank)
{
    if (rank == 11)
        return "Jack";
    else if (rank == 12)
        return "Queen";
    else if (rank == 13)
        return "King";
    else if (rank == 14)
        return "Ace";
    else if (rank == 10)
        return "10";
    else if (rank == 9)
        return "9";
    else if (rank == 8)
        return "8";
    else if (rank == 7)
        return "7";

    return "Unknown";
}

// Converts a suit letter into its name
const char *partnerGetSuitName(char suit)
{
    if (suit == 'H')
        return "Hearts";
    else if (suit == 'D')
        return "Diamonds";
    else if (suit == 'C')
        return "Clubs";
    else if (suit == 'S')
        return "Spades";

    return "Unknown";
}

// Converts a card name back into its rank number
int partnerGetRankValue(char rank[])
{
    if (strcmp(rank, "Jack") == 0)
        return 11;
    else if (strcmp(rank, "Queen") == 0)
        return 12;
    else if (strcmp(rank, "King") == 0)
        return 13;
    else if (strcmp(rank, "Ace") == 0)
        return 14;
    else if (strcmp(rank, "10") == 0)
        return 10;
    else if (strcmp(rank, "9") == 0)
        return 9;
    else if (strcmp(rank, "8") == 0)
        return 8;
    else if (strcmp(rank, "7") == 0)
        return 7;

    return 0;
}

// Converts a suit name back into its letter
char partnerGetSuitValue(char suit[])
{
    if (strcmp(suit, "Hearts") == 0)
        return 'H';
    else if (strcmp(suit, "Diamonds") == 0)
        return 'D';
    else if (strcmp(suit, "Clubs") == 0)
        return 'C';
    else if (strcmp(suit, "Spades") == 0)
        return 'S';

    return '\0';
}

// Saves partner's cards into a file
int savePartnerCards(Player *partner, int cardCount)
{
    FILE *file;
    
    // Checks whether the card count is valid
    if (cardCount < 0 || cardCount > HAND_SIZE)
    {
        printf("Invalid number of partner cards.\n");
        return 0;
    }
    
    // Opens the file in write mode
    file = fopen("partner_cards.txt", "w");
    
    if (file == NULL)
    {
        printf("Error opening partner cards file.\n");
        return 0;
    }
    
    // Save the number of remaining cards
    fprintf(file, "%d\n", cardCount);

    for (int i = 0; i < cardCount; i++)
    {
        fprintf(file, "%s of %s\n", partnerGetRankName(partner->hand[i].rank), partnerGetSuitName(partner->hand[i].suit));
    }

    fclose(file);

    return 1;
}

// Reads partner's cards from a file
int loadPartnerCards(Player *partner, int *cardCount)
{
    FILE *file;
    char rank[20];
    char suit[20];

    file = fopen("partner_cards.txt", "r");

    if (file == NULL)
    {
        printf("Error opening partner cards file.\n");
        return 0;
    }
    
    // Reads the number of remaining cards
    if (fscanf(file, "%d", cardCount) != 1)
    {
        printf("Error reading card count.\n");
        fclose(file);
        return 0;
    }
    
    // Check whether the card count is valid
    if (*cardCount < 0 || *cardCount > HAND_SIZE)
    {
        printf("Invalid card count in file.\n");
        fclose(file);
        return 0;
    }
    
    // Reads each card from the file
    for (int i = 0; i < *cardCount; i++)
    {
        if (fscanf(file, "%19s of %19s", rank, suit) != 2)
        {
            printf("Error reading partner's cards.\n");
            fclose(file);
            return 0;
        }

	// Converts the card names into game values
        partner->hand[i].rank = partnerGetRankValue(rank);
        partner->hand[i].suit = partnerGetSuitValue(suit);

        if (partner->hand[i].rank == 0 || partner->hand[i].suit == '\0')
        {
            printf("Invalid card found in file.\n");
            fclose(file);
            return 0;
        }
    }

    fclose(file);

    return 1;
}
