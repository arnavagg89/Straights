#ifndef _COMPUTER_
#define _COMPUTER_

#include "player.h"
#include <vector>
#include "human.h"


class Computer: public Player {
    public:
    // constructor functions
    Computer(int id);                   
    Computer(Player* H);  

    // destructor function      
    ~Computer();

    char makePlay(bool hearts[13], bool clubs[13] , bool spades[13] , bool diamonds[13]) override;
                                                // makes a play. overrides the player function
};

#endif
