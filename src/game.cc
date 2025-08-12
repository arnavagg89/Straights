#include"game.h"
#include <iostream>


using namespace std;

Game::~Game() {
    delete menu;
    for(int i =0; i < NUM_OF_PLAYERS; i ++ ) {
        delete players[i];
    }
    delete[] players;
}

void Game::setSeed(int argc, char *argv[]) {
    if(argc > 1) {
        istringstream X{argv[1]};
        X >> seed;
    } else {
        seed = -1;
    }
}

bool Game::is_over() {
    for(int i = 0; i < NUM_OF_PLAYERS; i++) {
        if(final_scores[i] >= POINTS_TO_END) {
            return true;
        }
    }
    return false;
}
void Game::playGame() {
    players = menu->makePlayers();                                  // creates and initializes 4 players 

    int finish = 0;
    do {
        GameRound *round = new GameRound{players, seed};            // creates a new round object 
        finish = round->startRound();                               // starts the new round 
        round->roundResults(final_scores);                          // prints the round results 
        if(finish == -1) {
            cout<<"The Game was Quit"<<endl;                        // handles the quit command
        }
        delete round;
    }while(!is_over() && finish == 0);                              // checks for winner or quit
    menu->printWinner(final_scores);                                // prints the winner after all rounds
}               