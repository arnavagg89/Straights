#ifndef _GAMEMENU_
#define _GAMEMENU_

#include "game.h"
#include "gameround.h"
#include "player.h"
#include "computer.h"
#include "human.h"
#include <vector>

using namespace std;

class GameMenu{
    public:
    void printTable(bool hearts[13], bool clubs[13] , bool spades[13] , bool diamonds[13]);
                                                    // prints the cards on table
    Player** makePlayers();                         // initializes the players
    void printWinner(int scores[4]);                // prints the winner at the end of the round
};

#endif