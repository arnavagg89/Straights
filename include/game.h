#ifndef _GAME_
#define _GAME_

#include"gameround.h"
#include "gamemenu.h"
#include "player.h"
#include <sstream>

#define POINTS_TO_END 80
#define NUM_OF_PLAYERS 4

class GameMenu;

class Game{
    GameMenu *menu{};
    Player **players;                     // 4 Objects of class player to represent each player 
    int seed = -1;                        // -1 is used when user does not provide an arguement 
    int final_scores[4] = {0};            // final scores of the 4 players
    bool is_over();                       // checks if any player reaches POINTS_TO_END

    public:
    ~Game();                    
    void playGame();                      // initials the game
    void setSeed(int argc, char *argv[]); // function to set the value of seed
};
#endif