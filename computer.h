#ifndef COMPUTER_H
#define COMPUTER_H

#include "game.h"

// Selects and plays a card using team-based strategy
Card playComputerCard(Player *player, int cardCount, char ledSuit,char trumpSuit, Card playedCards[], int playerOrder[], int cardsPlayed);

#endif
