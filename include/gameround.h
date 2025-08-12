#ifndef _GAMEROUND_
#define _GAMEROUND_

#include<vector>
#include "game.h"
#include "player.h"
#include "deck.h"
#include "card.h"
#include "gamemenu.h"

#define NUM_OF_PLAYERS 4

class GameMenu;

class GameRound {
    Deck deck{};
    GameMenu *menu{};
    int round_scores[4] = {0};                // scores of each round 
    int current_player = -1;            // tracker for the current turn 
    int seed = -1;
    bool hearts[13]{false};             // hearts on the table
    bool clubs[13]{false};              // clubs on the table
    bool spades[13]{false};             // spades on the table
    bool diamonds[13]{false};           // diamonds on the table
    
    Player** players;       
    void resetPlayer();                 // resets the player objects after each round
    void dealCards();                   // deals and distributes the cards for each player
    void findStartingPlayer();          // finds the person with 7S to start the round
    int playTurns();                    // plays turns of each player 
    void nextPlayer();                  // gives the turn to the new player 

    public:
    ~GameRound();
    GameRound(Player** players, int seed);            // initializes a new round
    int startRound();                                 // starts a new round 
    void roundResults(int scores[4]);                 // prints the round results 
};

#endif