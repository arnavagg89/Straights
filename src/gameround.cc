#include "gameround.h"
#include <vector>
#include "iostream"

using namespace std;


GameRound::GameRound(Player** p, int s) {
    round_scores[4] = {0};
    players = p;
    seed = s;
}

GameRound::~GameRound() {
    delete menu;
}

void GameRound::dealCards() {
    deck.shuffleCards(seed);
    deck.distribute(players);
}

void GameRound::findStartingPlayer() {
    bool found = false;                                 // false if player cannot be found
    for(int i = 0; i < NUM_OF_PLAYERS; i++) {
        found = players[i]->findCard(SEVEN, SPADE);
        if(found) {
            current_player = i;
            break;
        }
    }
}

void GameRound::nextPlayer() {
    if(current_player < NUM_OF_PLAYERS - 1) {
        current_player++;
    } else if(current_player == NUM_OF_PLAYERS - 1) {
        current_player = 0;
    }
}

void GameRound::roundResults(int scores[4]) {
    for( int i = 0; i < 4; i++ ) {
        round_scores[i] = players[i]->getPlayerScore();
    }

    for (int i = 0; i < NUM_OF_PLAYERS; i++) {
        cout << "Player" << i + 1<<"'s discards:";
        players[i]->printDiscards();
        cout << endl;
        cout << "Player" << i + 1<<"'s score: ";
        cout << scores[i] << " + " << round_scores[i] << " = " <<scores[i] + round_scores[i];
        scores[i] += round_scores[i];
        cout << endl;
    }
}

void GameRound::resetPlayer() {
    for(int i = 0; i < NUM_OF_PLAYERS; i++) {
        players[i]->reset();
    }    
    
}

int GameRound::startRound() {
    int finish = 0;                         // a check for successfull execution, -1 if the game has been quit 
    resetPlayer();                          // resets the players hand, discard, scores for the new round.
    dealCards();
    cout<<"A new round begins. ";
    findStartingPlayer();                   // initializes the value of current_player with the player with 7S
    cout<<"It's Player"<<current_player + 1 <<"'s turn to play."<<endl;
    finish = playTurns();
    return finish;
}

int GameRound::playTurns() {
    for( int i = 0; i < 52; i++) {
        cout<<endl;
        cout<<"Player"<<current_player+1<<"'s Turn!" <<endl;
        cout<<"Cards on the table:" <<endl;                         
        menu->printTable(hearts, clubs, spades, diamonds);          // prints the cards on the table
        cout<<"Your hand:"; 
        players[current_player]->printHand();                       // prints the cards in hand 
        cout <<endl;
        cout<<"Legal plays:";
        players[current_player]->getLegalMoves(hearts, clubs, spades, diamonds);    // prints the legal moves available to the player 
        cout <<endl;

        char command;

        do {
            command = players[current_player]->makePlay(hearts, clubs, spades, diamonds);
            if(command == 'd') {
                deck.printDeck();
            }
             else if(command == 'q') {
                cout<<"Game has been QUIT." <<endl;
                return -1;
            } 
            else if(command == 'r') {
                cout<<"Player"<<current_player + 1<<" ragequits. A computer will now take over." <<endl;
                Player* new_comp = new Computer(players[current_player]);           // creates a pointer to the previous object of human class
                delete players[current_player];                                     
                players[current_player] = new_comp;                                 // copies the pointer 
            }
        }while(command != 'p');

        nextPlayer();
    }
    return 0;
}

