# CIS 7 Course Project Case 4: Casino Blackjack

**Authors:** J Miguel Belarmino

**Date Published:** December 7, 2026

## Project Description

This project is a C++ Blackjack game where one player plays against the dealer. Each round starts with one shuffled 52-card deck. The player starts the game with $100 in play money and can hit, stand, double down, or split when the option is available. The dealer shows one card during the player's turn, then reveals the hidden card and follows the rule of hitting on 16 or lower and standing on 17 or higher when a dealer turn is needed.

The program shows the player's chance of winning **if they stand with their current hand**. It displays the chance before a hit and recalculates it after the new card is drawn. If the player busts, the chance of winning is 0%.

## Programming Approach

- **Cards and hands:** The `Card` struct stores a card's rank and suit. The `Hand` struct stores the cards in a vector along with the bet and whether the hand came from a split.
- **Deck and scoring:** The program builds and shuffles a 52-card deck each round. Face cards count as 10, and an ace counts as 11 unless counting it as 1 is needed to avoid busting. The balance and bets are stored in cents.
- **Win probability:** The program starts with the full deck counts and removes the visible cards. It treats the dealer's hidden card as one of the unseen cards. For each possible dealer draw, it divides the number of remaining cards of that value by the total number of unseen cards. A recursive function follows the possible dealer draws and adds the probabilities of the outcomes where the player wins. A tie is a push and is excluded from the win percentage.

## Source Files

| File | Purpose |
| --- | --- |
| `src/main.cpp` | Runs the game and handles the deck, scoring, betting, and probability calculations. |
| `src/Card.h` | Defines the `Card` and `Hand` structs. |

## How to Build and Run

Open the repository folder in Terminal and run:

```bash
clang++ -std=c++17 src/main.cpp -o blackjack
./blackjack
```

1. Enter a whole-dollar bet.
2. Enter `1` to hit or `2` to stand. Enter `3` to double down or `4` to split when those options appear.
3. After the round, review the result and your updated balance.
4. Enter `0` at the betting prompt to quit.

## Documentation

- [Project documentation](CIS7_Casino_Blackjack/Documentation/CIS7_Blackjack_Documentation.docx)
- [Pseudocode](CIS7_Casino_Blackjack/Documentation/CIS7_Blackjack_Pseudocode.docx)
- [Test-run screenshots](CIS7_Casino_Blackjack/Test_Runs)
