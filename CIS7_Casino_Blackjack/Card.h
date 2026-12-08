/*
 * File:   Card.h
 * Author: J Miguel Belarmino
 * Purpose: Specification for the Card and Player structures
 */

#ifndef CARD_H
#define CARD_H

#include <vector>

struct Card {
    int rank;
    int suit;
};

struct Hand {
    std::vector<Card> cards;
    int bet = 0;
    bool fromSplit = false;
};

struct Player {
    int chips;
    int bet;
    int wins;
    int rounds;
};

#endif /* CARD_H */
