#include "score.h"

// Calculates points awarded to the winning team
int calculatePoints(int winningTeam, int trumpTeam, int specialDeal)
{
    if (specialDeal == 1)
    {
        return 2;
    }
    else if (winningTeam == trumpTeam)
    {
        return 1;
    }
    else
    {
        return 2;
    }
}

