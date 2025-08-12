#include <iostream>
#include "gamemenu.h"
#include<string>

using namespace std;

#define RANK_COUNT 13
#define NUM_OF_PLAYERS 4

void GameMenu::printTable(bool hearts[13], bool clubs[13] , bool spades[13] , bool diamonds[13]) {
    string ranks[RANK_COUNT] = { "A", "2", "3", "4", "5", "6",
		"7", "8", "9", "10", "J", "Q", "K" };
    
    
    cout<<"Clubs: ";
    for(int i = 0; i < 13; i++) {
        if(clubs[i]) {
            cout << ranks[i] << " ";
        }
    }
    cout<<endl;

    cout<<"Diamonds: ";
    for(int i = 0; i < 13; i++) {
        if(diamonds[i]) {
            cout << ranks[i] << " ";
        }
    }
    cout<<endl;
        
    cout<<"Hearts: ";
    for(int i = 0; i < 13; i++) {
        if(hearts[i]) {
            cout << ranks[i] << " ";
        }
    }
    cout<<endl;

    cout<<"Spades: ";
    for(int i = 0; i < 13; i++) {
        if(spades[i]) {
            cout << ranks[i] << " ";
        }
    }
    cout<<endl;
}

Player** GameMenu::makePlayers() {
    Player **players = new Player* [4];
    for(int i = 0; i < NUM_OF_PLAYERS; i++) {
        bool input = false;
        string type;
        do {
            // input = false;
            cout<< "Is Player"<< i + 1 <<" a human (h) or a computer (c)?" <<endl;
            getline(cin, type);
            if(type == "h" || type == "H") {
                players[i] = new Human(i + 1);
                input = true;
                break;
            } else if (type == "c" || type == "C"){
                players[i] = new Computer(i + 1);
                input = true;
                break;    
            } else {
                cout<<"Enter either h or c" <<endl;
            }
        } while(input == false);
    }
    return players;
}

void GameMenu::printWinner(int scores[4]) {
    int min = INT8_MAX;
    for(int i = 0; i < NUM_OF_PLAYERS; i++) {
        if(scores[i] < min) {
            min = scores[i];
        }
    }

    for(int i = 0; i < NUM_OF_PLAYERS; i++) {
        if(scores[i] == min) {
            cout<<"Player" <<i + 1 <<" wins!"<<endl;
        }
    }
}

