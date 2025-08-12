#ifndef _PLAYER_
#define _PLAYER_

#include <vector>
#include "card.h"


class Player{ 

    protected:
    std::vector<Card> hand;                     // cards in hand for the player
    int player_id;                              // player number
    int round_score;                            // player's round score 
    char player_type;                           // type of player (h/c)
    std::vector<Card> discards;                 // cards discarded by the player
    bool isLegal(Card, bool hearts[13], bool clubs[13] , bool spades[13] , bool diamonds[13]);
                                                // returns true if the card is a legal move
    public:
    void reset();                               // resets the player's score, hand and discards
    void printHand();                           // prints the player's hand
    void printDiscards();                       // prints the player's discards
    bool findCard(Rank, Suit);                  // returns true if a card can be found in players hand
    void getLegalMoves(bool hearts[13], bool clubs[13] , bool spades[13] , bool diamonds[13]);
                                                // prints the available legal moves of player 
    virtual char makePlay(bool hearts[13], bool clubs[13] , bool spades[13] , bool diamonds[13]) = 0;
                                                // plays a move 
    // Accessor Functions
    int getId();                                // returns the player_id
    int getPlayerScore();                       // returns the player_score
    char getType();                             // returns the type of player
    std::vector<Card> getHand();                // returns the hand of player
    std::vector<Card> getDiscards();            // returns of discards of player
    // Mutator Functions
    void setHand(Card);                         // adds a card to the hand
};

#endif
