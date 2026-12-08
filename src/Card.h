/*
 * File:   Card.h
 * Author: J Miguel Belarmino
 * Purpose: Specification for the Card and Hand structures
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

#endif /* CARD_H */
