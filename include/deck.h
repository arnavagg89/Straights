#ifndef _DECK_
#define _DECK_

#include "card.h"
#include "player.h"
#include <vector>

class Deck {
    std::vector<Card> deck;                 // stores 52 cards of a deck

    public:
    Deck();                                 // creates a deck of cards
    ~Deck();
    void shuffleCards(int seed);            // shuffles the cards using the seed
    void distribute(Player **players);      // distributes the cards between the four players
    void printDeck();                       // prints the decks
};

#endif
