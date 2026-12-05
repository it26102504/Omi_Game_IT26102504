#ifndef PARTNER_H
#define PARTNER_H

#include "game.h"

// Saves partner's cards into a file
int savePartnerCards(Player *partner, int cardCount);

// Reads partner's cards from a file
int loadPartnerCards(Player *partner, int *cardCount);

#endif
