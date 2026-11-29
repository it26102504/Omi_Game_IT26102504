#ifndef PLAYER_H
#define PLAYER_H

#include "game.h"

// Handles Player 1's card selection, validation, and removal of the played card.
Card playHumanCard(Player *player, int cardCount, char ledSuit);

#endif
