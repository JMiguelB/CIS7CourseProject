/*
 * File:   main.cpp
 * Author: J Miguel Belarmino
 * Created on Dec 7, 2026
 * Purpose: CIS 7 Course Project - Case 4: Casino Blackjack
 *          One 52-card deck. Bets are stored in cents.
 */

//System Libraries
#include <algorithm>
#include <array>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <vector>

using namespace std;

//User Libraries
#include "Card.h"

//Global Constants not Variables
//Science, Math, Conversions, Dimensions

struct Score {
    int total = 0;
    int acesAsEleven = 0;
};

enum Result { WIN, PUSH, LOSE };

using Counts = array<int, 11>;

//Function Prototypes
int cardValue(Card);
Score addCard(Score, int);
Score scoreHand(const Hand&);
bool isBlackjack(const Hand&);
Result getResult(int, bool, int, bool);
float dealerDraws(int, Score, Counts&, int);
float winChance(const Hand&, Card, const vector<Hand>&);
vector<Card> makeDeck(mt19937&);
Card drawCard(vector<Card>&);
void printCard(Card);
void printHand(const Hand&);
void printChance(const string&, const vector<Hand>&, size_t, Card);
bool getChoice(int&, int, int);
bool playHand(vector<Hand>&, size_t, Card, vector<Card>&, int&);
bool playRound(int, int&, mt19937&);

int cardValue(Card card) {
    return min(card.rank, 10);
}

Score addCard(Score score, int value) {
    score.total += value;
    if (value == 1) {
        score.total += 10;
        ++score.acesAsEleven;
    }
    while (score.total > 21 && score.acesAsEleven > 0) {
        score.total -= 10;
        --score.acesAsEleven;
    }
    return score;
}

Score scoreHand(const Hand &hand) {
    Score score;
    for (Card card : hand.cards)
        score = addCard(score, cardValue(card));
    return score;
}

bool isBlackjack(const Hand &hand) {
    return !hand.fromSplit && hand.cards.size() == 2 &&
           scoreHand(hand).total == 21;
}

Result getResult(int player, bool blackjack, int dealer, bool dealerBlackjack) {
    if (player > 21)
        return LOSE;
    if (dealerBlackjack)
        return blackjack ? PUSH : LOSE;
    if (blackjack || dealer > 21 || player > dealer)
        return WIN;
    return player == dealer ? PUSH : LOSE;
}

// Follow each possible dealer draw and add its weighted winning outcomes.
float dealerDraws(int player, Score dealer, Counts &unseen, int remaining) {
    if (dealer.total >= 17 || remaining == 0)
        return getResult(player, false, dealer.total, false) == WIN ? 1.0f : 0.0f;

    float chance = 0.0f;
    for (int value = 1; value <= 10; ++value) {
        int copies = unseen[value];
        if (copies == 0)
            continue;
        --unseen[value];
        chance += (static_cast<float>(copies) / remaining) *
                  dealerDraws(player, addCard(dealer, value), unseen, remaining - 1);
        ++unseen[value];
    }
    return chance;
}

// Only public cards are removed. The hole card is still in the unseen pool.
float winChance(const Hand &player, Card upcard, const vector<Hand> &hands) {
    int total = scoreHand(player).total;
    if (total > 21)
        return 0.0f;

    Counts unseen{};
    unseen.fill(4);
    unseen[0] = 0;
    unseen[10] = 16;
    --unseen[cardValue(upcard)];
    int remaining = 51;
    for (const Hand &hand : hands) {
        for (Card card : hand.cards) {
            --unseen[cardValue(card)];
            --remaining;
        }
    }

    float chance = 0.0f;
    bool natural = isBlackjack(player);
    Score upcardScore = addCard(Score{}, cardValue(upcard));
    for (int value = 1; value <= 10; ++value) {
        int copies = unseen[value];
        if (copies == 0)
            continue;
        Score dealer = addCard(upcardScore, value);
        // A dealer blackjack ends this branch before any dealer hits.
        float branch;
        if (natural || dealer.total == 21) {
            branch = getResult(total, natural, dealer.total, dealer.total == 21) == WIN;
        } else {
            --unseen[value];
            branch = dealerDraws(total, dealer, unseen, remaining - 1);
            ++unseen[value];
        }
        chance += (static_cast<float>(copies) / remaining) * branch;
    }
    return chance;
}

// Make and shuffle a fresh deck for each round.
vector<Card> makeDeck(mt19937 &randomEngine) {
    vector<Card> deck;
    for (int suit = 0; suit < 4; ++suit)
        for (int rank = 1; rank <= 13; ++rank)
            deck.push_back({rank, suit});
    shuffle(deck.begin(), deck.end(), randomEngine);
    return deck;
}

Card drawCard(vector<Card> &deck) {
    Card card = deck.back();
    deck.pop_back();
    return card;
}

void printCard(Card card) {
    const string ranks[] = {"", "A", "2", "3", "4", "5", "6", "7",
                            "8", "9", "10", "J", "Q", "K"};
    const char suits[] = {'C', 'D', 'H', 'S'};
    cout << ranks[card.rank] << suits[card.suit];
}

void printHand(const Hand &hand) {
    for (Card card : hand.cards) {
        printCard(card);
        cout << ' ';
    }
    Score score = scoreHand(hand);
    cout << "(total " << score.total;
    if (score.acesAsEleven > 0)
        cout << ", soft";
    cout << ")\n";
}

void printChance(const string &label, const vector<Hand> &hands,
                 size_t index, Card upcard) {
    cout << label << " win chance if you stand: "
         << fixed << setprecision(2)
         << 100 * winChance(hands[index], upcard, hands) << "%\n";
}

// Return false on end-of-input so the game can exit cleanly.
bool getChoice(int &choice, int low, int high) {
    while (true) {
        if (cin >> choice && choice >= low && choice <= high) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return true;
        }
        if (cin.eof() || cin.bad())
            return false;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a number from " << low << " to " << high << ": ";
    }
}

bool playHand(vector<Hand> &hands, size_t index, Card upcard,
              vector<Card> &deck, int &balance) {
    while (true) {
        //Display the player's current hand and stand probability.
        Hand &hand = hands[index];
        cout << "\nPlayer hand " << index + 1 << ": ";
        printHand(hand);
        printChance("Current", hands, index, upcard);
        if (scoreHand(hand).total >= 21)
            return true;

        //Check which menu actions are allowed for this hand.
        bool canDouble = hand.cards.size() == 2 && balance >= hand.bet;
        bool canSplit = hands.size() == 1 && canDouble &&
                        hand.cards[0].rank == hand.cards[1].rank;
        cout << "1. Hit  2. Stand";
        if (canDouble)
            cout << "  3. Double down";
        if (canSplit)
            cout << "  4. Split";
        cout << "\nChoice: ";

        int choice;
        if (!getChoice(choice, 1, canSplit ? 4 : (canDouble ? 3 : 2)))
            return false;
        //Process the player's menu choice.
        if (choice == 2)
            return true;
        if (choice == 4) {
            int bet = hand.bet;
            Card secondCard = hand.cards.back();
            hand.cards.pop_back();
            hand.fromSplit = true;
            hand.cards.push_back(drawCard(deck));
            hands.push_back({{secondCard, drawCard(deck)}, bet, true});
            balance -= bet;
            if (secondCard.rank == 1) {
                cout << "Split aces get one card each.\n";
                for (size_t i = 0; i < hands.size(); ++i) {
                    cout << "Player hand " << i + 1 << ": ";
                    printHand(hands[i]);
                    printChance("Current", hands, i, upcard);
                }
                return true;
            }
            continue;
        }

        if (choice == 3) {
            balance -= hand.bet;
            hand.bet *= 2;
        }
        //Draw one card and recalculate the stand probability.
        printChance("Before draw", hands, index, upcard);
        hand.cards.push_back(drawCard(deck));
        cout << "After draw, player hand " << index + 1 << ": ";
        printHand(hand);
        printChance("After draw", hands, index, upcard);
        if (scoreHand(hand).total >= 21 || choice == 3)
            return true;
    }
}

bool playRound(int bet, int &balance, mt19937 &randomEngine) {
    //Initialize the deck and starting hands.
    vector<Card> deck = makeDeck(randomEngine);
    vector<Hand> hands(1);
    Hand dealer;
    hands[0].bet = bet;
    balance -= bet;
    //Deal two cards to the player and dealer.
    for (int i = 0; i < 2; ++i) {
        hands[0].cards.push_back(drawCard(deck));
        dealer.cards.push_back(drawCard(deck));
    }

    Card upcard = dealer.cards.front();
    cout << "\nDealer hand: ";
    printCard(upcard);
    cout << " [hidden]\n";

    for (size_t i = 0; i < hands.size(); ++i) {
        // Split aces were already dealt their one allowed card.
        if (i == 1 && hands[i].cards.front().rank == 1)
            break;
        if (!playHand(hands, i, upcard, deck, balance))
            return false;
    }

    //Apply dealer rules after all player hands finish.
    bool dealerNatural = isBlackjack(dealer);
    bool dealerMustPlay = any_of(hands.begin(), hands.end(), [](const Hand &hand) {
        return scoreHand(hand).total <= 21 && !isBlackjack(hand);
    });
    if (dealerMustPlay && !dealerNatural) {
        while (scoreHand(dealer).total <= 16)
            dealer.cards.push_back(drawCard(deck));
    }
    cout << "\nDealer final hand: ";
    printHand(dealer);

    //Compare each player hand with the dealer hand.
    for (size_t i = 0; i < hands.size(); ++i) {
        const Hand &hand = hands[i];
        bool natural = isBlackjack(hand);
        Result result = getResult(scoreHand(hand).total, natural,
                                  scoreHand(dealer).total, dealerNatural);
        cout << "Hand " << i + 1 << ": ";
        printHand(hand);
        if (result == WIN) {
            balance += natural ? hand.bet * 5 / 2 : hand.bet * 2;
            cout << (natural ? "Blackjack! Pays 3:2.\n" : "You win!\n");
        } else if (result == PUSH) {
            balance += hand.bet;
            cout << "Push. Bet returned.\n";
        } else {
            cout << "You lose.\n";
        }
    }
    return true;
}

//Execution begins here at main
int main() {
    //Declare and initialize variables.
    mt19937 randomEngine(random_device{}());
    int balance = 10000;

    //Map/Process the Inputs -> Outputs
    cout << "CIS 7 - Casino Blackjack\n";
    while (balance >= 100) {
        cout << "\nBalance: $" << fixed << setprecision(2) << balance / 100.0
             << "\nEnter a whole-dollar bet (0 to quit): ";
        int dollars;
        if (!getChoice(dollars, 0, balance / 100) || dollars == 0)
            break;
        if (!playRound(dollars * 100, balance, randomEngine))
            break;
    }
    cout << "\nFinal balance: $" << fixed << setprecision(2) << balance / 100.0 << '\n';
    return 0;
}
