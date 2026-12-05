#include <stdio.h>
#include "log.h"

// Converts card rank into a readable name
const char *getRankName(int rank)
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
    else
        return "Unknown";
}

// Converts suit letter into a readable name
const char *getSuitName(char suit)
{
    if (suit == 'H')
        return "Hearts";
    else if (suit == 'D')
        return "Diamonds";
    else if (suit == 'C')
        return "Clubs";
    else if (suit == 'S')
        return "Spades";
    else
        return "Unknown";
}

// Creates a new game log file
void initializeLog(void)
{
    FILE *logFile;

    logFile = fopen("game_log.txt", "w");

    if (logFile == NULL)
    {
        printf("Error creating log file.\n");
        return;
    }

    fprintf(logFile, "========== OMI GAME LOG ==========\n\n");

    fclose(logFile);
}

// Records trump selection
void logTrumpSelection(int dealNumber, int playerNo, char trumpSuit)
{
    FILE *logFile;

    logFile = fopen("game_log.txt", "a");

    if (logFile == NULL)
    {
        printf("Error opening log file.\n");
        return;
    }

    fprintf(logFile, "Deal %d: Player %d selected trump: %s\n",
            dealNumber, playerNo, getSuitName(trumpSuit));

    fclose(logFile);
}

// Records a player's card
void logCardPlayed(int dealNumber, int trickNumber,
                   int playerNo, Card card)
{
    FILE *logFile;

    logFile = fopen("game_log.txt", "a");

    if (logFile == NULL)
    {
        printf("Error opening log file.\n");
        return;
    }

    fprintf(logFile,
            "Deal %d, Trick %d: Player %d played %s of %s\n",
            dealNumber, trickNumber, playerNo,
            getRankName(card.rank), getSuitName(card.suit));

    fclose(logFile);
}

// Records the trick winner
void logTrickWinner(int dealNumber, int trickNumber, int winner)
{
    FILE *logFile;

    logFile = fopen("game_log.txt", "a");

    if (logFile == NULL)
    {
        printf("Error opening log file.\n");
        return;
    }

    fprintf(logFile, "Deal %d, Trick %d: Player %d won\n",
            dealNumber, trickNumber, winner);

    fclose(logFile);
}

// Records the deal result and scores
void logDealResult(int dealNumber, int winningTeam,
                   int team1Tricks, int team2Tricks,
                   int points, int team1Score, int team2Score)
{
    FILE *logFile;

    logFile = fopen("game_log.txt", "a");

    if (logFile == NULL)
    {
        printf("Error opening log file.\n");
        return;
    }

    fprintf(logFile, "\n========== DEAL %d RESULTS ==========\n",
            dealNumber);

    fprintf(logFile, "Team 1 Tricks: %d\n", team1Tricks);
    fprintf(logFile, "Team 2 Tricks: %d\n", team2Tricks);

    if (winningTeam == 0)
    {
        fprintf(logFile, "The deal ended in a draw.\n");
    }
    else
    {
        fprintf(logFile, "Winning Team: Team %d\n", winningTeam);
        fprintf(logFile, "Points Awarded: %d\n", points);
    }

    fprintf(logFile, "Team 1 Score: %d\n", team1Score);
    fprintf(logFile, "Team 2 Score: %d\n\n", team2Score);

    fclose(logFile);
}

// Records the final match result
void logFinalResult(int winningTeam,
                    int team1Score, int team2Score)
{
    FILE *logFile;

    logFile = fopen("game_log.txt", "a");

    if (logFile == NULL)
    {
        printf("Error opening log file.\n");
        return;
    }

    fprintf(logFile, "\n========== FINAL MATCH RESULT ==========\n");

    fprintf(logFile, "Winning Team: Team %d\n", winningTeam);
    fprintf(logFile, "Final Team 1 Score: %d\n", team1Score);
    fprintf(logFile, "Final Team 2 Score: %d\n", team2Score);

    fclose(logFile);
}
