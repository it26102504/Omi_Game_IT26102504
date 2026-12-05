#include<stdio.h>
#include<stdlib.h>
#include <time.h>
#include "card.h"
#include "game.h"
#include "player.h"
#include "computer.h"
#include "trick.h"
#include "score.h"
#include "log.h"
#include "partner.h"

// Computer selects a random trump suit
char selectComputerTrump(void)
{
    char suits[4] =
    {  
	    'C', 'D', 'H', 'S'
    };

    int choice = rand() % 4;

    return suits[choice];
}

 // Display the full trump suit name
void displayTrumpName(char trumpSuit)
{
    if (trumpSuit == 'H')
    {
        printf("Hearts");
    }
    else if (trumpSuit == 'D')
    {
        printf("Diamonds");
    }
    else if (trumpSuit == 'C')
    {
        printf("Clubs");
    }
    else if (trumpSuit == 'S')
    {
        printf("Spades");
    }
}

int main(void)
{
    // Initialize the random number generator	
    srand(time(NULL));

    // Initialize the game log
    initializeLog();

    Card deck[DECK_SIZE];

    createDeck(deck);
    shuffleDeck(deck);

    Player players[PLAYER_COUNT];

    displayWelcome();
    displayTeams();

    // Initialize team scores
    int team1Score = 0;
    int team2Score = 0;

    // Player 1 selects trump in the first deal
    int trumpSelector = 0;

    // Player 1 starts the first trick
    int startingPlayer = 0;

    // Checks whether the next deal is a special deal
    int specialDeal = 0;
    
    // Count the number of deals played in the game
    int dealNumber = 1;

    // Continue until a team reaches 10 points
    while (team1Score < 10 && team2Score < 10)
    {
    
    printf("\n---------- DEAL NO. %d ----------\n", dealNumber);
    

      // Create and shuffle the deck
        createDeck(deck);
        shuffleDeck(deck);

        // Initialize player numbers
        for (int p = 0; p < PLAYER_COUNT; p++)
        {
            players[p].playerNo = p + 1;
        }

    // Deal first 4 cards to players
    dealFirstFourCards(deck, players);

    // Save Player 3's first 4 cards
    if (savePartnerCards(&players[2], 4) == 0)
    {
       printf("Failed to save partner cards.\n");
    }

    // Display your first 4 cards
    printf("\nYour first 4 cards:\n");
    displayCards(players[0].hand, 4);

    // Select trump
    char trumpSuit;

        if (trumpSelector == 0)
        {
            trumpSuit = selectTrump();
        }
        else
        {   
	    
            // Computer player selects a random trump suit
            trumpSuit = selectComputerTrump();

            printf("\nPlayer %d selected trump: ", trumpSelector + 1);

	    displayTrumpName(trumpSuit);
             printf("\n");
        }

	// Record trump selection
        logTrumpSelection(dealNumber, trumpSelector + 1, trumpSuit);
       
       // The player who selects trump starts the first trick	
       startingPlayer = trumpSelector;

      // Find the team that selected trump
      int trumpTeam;

        if (trumpSelector == 0 || trumpSelector == 2)
        {
            trumpTeam = 1;
        }
        else
        {
            trumpTeam = 2;
        }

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

    // Save Player 3's cards
    if (savePartnerCards(&players[2], HAND_SIZE) == 0)
    {
         printf("Failed to save partner cards.\n");
    }

     // Count tricks won by each team
     int team1Tricks = 0;
     int team2Tricks = 0;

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
                // Load Player 3's cards from the file
                    if (currentPlayer == 2)
                    {
                        if (loadPartnerCards( &players[2], &cardsRemaining[2]) == 0)
                        {
                            printf("Failed to load partner cards.\n");
                        }
                    }

                // Computer player plays a card
                playedCard = playComputerCard(&players[currentPlayer],cardsRemaining[currentPlayer],ledSuit,trumpSuit,playedCards, playerOrder, i);
            }

	    // Record the played card
             logCardPlayed(dealNumber, trick + 1, currentPlayer + 1, playedCard );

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

	    // Update Player 3's remaining cards in the file
                if (currentPlayer == 2)
                {
                    if (savePartnerCards( &players[2], cardsRemaining[2]) == 0)
                    {
                        printf("Failed to update partner cards.\n");
                    }
                }
            }

        // Find the winner of the trick
        int trickWinner = determineTrickWinner(playedCards,playerOrder, trumpSuit );

        // Display the trick winner
        printf("\nTrick %d Winner: Player %d\n", trick + 1, trickWinner + 1);

	// Record the trick winner
         logTrickWinner( dealNumber, trick + 1, trickWinner + 1 );

            // Count tricks won by each team
            if (trickWinner == 0 || trickWinner == 2)
            {
                team1Tricks++;
            }
            else
            {
                team2Tricks++;
            }

        // Previous trick winner starts the next trick
        startingPlayer = trickWinner;
    }

      // Display deal results
        
        printf("\n---------- DEAL RESULTS ----------\n");
        

        // Find the winning team
        int winningTeam = 0;
        
	int points = 0;

        if (team1Tricks > team2Tricks)
        {
            winningTeam = 1;
        }
        else if (team2Tricks > team1Tricks)
        {
            winningTeam = 2;
        }

        // Check whether the deal ended in a draw
        if (winningTeam == 0)
        {
            printf("\nThe deal ended in a draw!\n");

            // The next deal becomes a special deal
            specialDeal = 1;
        }
        else
        {
            // Calculate points of each team
            points = calculatePoints(winningTeam,trumpTeam,specialDeal);

            // Add points to the winning team's score
            if (winningTeam == 1)
            {
                team1Score = team1Score + points;
            }
            else
            {
                team2Score = team2Score + points;
            }

            printf("\nTeam %d wins the deal!\n", winningTeam);
            printf("Points awarded: %d\n", points);

            // Special deal is completed
            specialDeal = 0;
        }

        // Display current scores
        
        printf("\n---------- MATCH SCORES ----------\n");
        

        printf("Team 1 Score: %d\n", team1Score);
        printf("Team 2 Score: %d\n", team2Score);

	// Record deal result and updated scores
        logDealResult( dealNumber, winningTeam, team1Tricks, team2Tricks, points, team1Score, team2Score);

        // Move trump selection to the next player
        trumpSelector = (trumpSelector + 1) % PLAYER_COUNT;

        // Move to the next deal
        dealNumber++;
    }

    // Display final match result
    
    printf("\n---------- MATCH RESULT ----------\n");

    int finalWinner;
    
    if (team1Score >= 10)
    {
        printf("Team 1 is the MATCH WINNER!\n");
    }
    else
    {
        printf("Team 2 is the MATCH WINNER!\n");
    }
    
    // Display Final Scores
    printf("\nFinal Team 1 Score: %d\n", team1Score);
    printf("Final Team 2 Score: %d\n", team2Score);

    // Record final match result
    logFinalResult(finalWinner, team1Score,team2Score);
    
    printf("\nThank you for playing Omi!\n");

    return 0;
}




