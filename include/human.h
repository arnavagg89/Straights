#ifndef _HUMAN_
#define _HUMAN_

#include "player.h"
#include "computer.h"
#include <sstream>
#include <vector>

enum Command { PLAY, DISCARD, DECK, QUIT, RAGEQUIT };       // all available commands

class Human: public Player {
    Card c{ACE, SPADE};                     // dummy card, is replaced by new card played or discarded by player
    Command command;                        // command made by the player
    void getCommand();                      // stores the command made by the player
    int playLegal(bool hearts[13], bool clubs[13] , bool spades[13] , bool diamonds[13]);
                                            // plays a legal card 
    int playDiscard(bool hearts[13], bool clubs[13] , bool spades[13] , bool diamonds[13]);
                                            // discards a non legal card
    public:
    // constructor functions
    Human(int id);
    Human(Player* h);

    // destructor functions
    ~Human();

    char makePlay(bool hearts[13], bool clubs[13] , bool spades[13] , bool diamonds[13]) override;
                                            // makes a play. overrides the player function
};

#endif
