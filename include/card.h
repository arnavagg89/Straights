#ifndef _CARD_
#define _CARD_

#include<ostream>
#include<istream>

#define CARD_COUNT 52
#define SUIT_COUNT 4
#define RANK_COUNT 13

enum Suit { SPADE, CLUB, DIAMOND, HEART};       //suits in a deck of cards
enum Rank {
    ACE, TWO, THREE, FOUR, FIVE, SIX, SEVEN,    //ranks in a deck of cards
    EIGHT, NINE, TEN, JACK, QUEEN, KING
};

class Card {
    Suit suit;
    Rank rank;

    public:
    Card(Rank, Suit);                           // creates a card

    // accessor functions
    Suit getSuit() const;                       // returns the suit of the card
    Rank getRank() const;                       // returns the rank of the card
    int getPoint() const;                       // returns the point of the rank

    // mutator functions
    void setSuit(Suit s);
    void setRank(Rank r);
};

bool operator==(const Card &a, const Card &b);  // returns true if two cards are the same

std::ostream &operator<<(std::ostream &, const Card &); // output operator
std::istream &operator>>(std::istream &, Card &);       // input operator

#endif
