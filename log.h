#ifndef LOG_H
#define LOG_H

#include "card.h"

// Creates a new game log
void initializeLog(void);

// Records trump selection
void logTrumpSelection(int dealNumber, int playerNo, char trumpSuit);

// Records a player's card play
void logCardPlayed(int dealNumber, int trickNumber,
                   int playerNo, Card card);

// Records the winner of a trick
void logTrickWinner(int dealNumber, int trickNumber, int winner);

// Records the deal result and updated scores
void logDealResult(int dealNumber, int winningTeam,
                   int team1Tricks, int team2Tricks,
                   int points, int team1Score, int team2Score);

// Records the final match result
void logFinalResult(int winningTeam,
                    int team1Score, int team2Score);

#endif
