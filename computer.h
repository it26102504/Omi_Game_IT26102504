#ifndef COMPUTER_H
#define COMPUTER_H

#include "game.h"

// Selects and removes a random valid card from  computer player
Card playComputerCard(Player *player, int cardCount, char ledSuit,char trumpSuit);

#endif
