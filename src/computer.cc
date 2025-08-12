#include "computer.h"
#include <iostream>

using namespace std;

Computer::Computer(int id) {
    player_id = id;
    player_type = 'c';
    round_score = 0;
}

Computer::~Computer() {
    hand.clear();
    discards.clear();
}

Computer::Computer(Player *h) {
    player_id = h->getId();
    player_type = 'c';
    round_score = h->getPlayerScore(); 
    hand.clear();
    discards.clear();
    for(auto it : h->getHand()) {
        hand.emplace_back(it);
    }
    for(auto it : h->getDiscards()) {
        discards.emplace_back(it);
    }
}

char Computer::makePlay(bool hearts[13], bool clubs[13] , bool spades[13] , bool diamonds[13]) {
    int pos_counter = 0;
    bool legal_exists = false;
    bool spade7 = false;
    for(auto it : hand) {
        if(it == Card(SEVEN, SPADE)) {
        spade7 = true;
        }   
    }
    for(auto it : hand) {
        if(spade7 == true && !(it == Card(SEVEN, SPADE))) {
            pos_counter++;
            continue;
        }
        if(isLegal(it, hearts, clubs, spades, diamonds)) {
            cout << "Player" <<player_id<<" plays " << it <<endl;
            if(it.getSuit() == HEART) {
                hearts[it.getPoint() - 1] = true;
            }
            if(it.getSuit() == CLUB) {
                clubs[it.getPoint() - 1] = true;
            }
            if(it.getSuit() == DIAMOND) {
                diamonds[it.getPoint() - 1] = true;
            }
            if(it.getSuit() == SPADE) {
                spades[it.getPoint() - 1] = true;
            }
            hand.erase(hand.begin() + pos_counter);
            legal_exists = true;

            break;
        }
        pos_counter++;
    }
    
    pos_counter = 0;
    if(legal_exists == false) {
        for (auto it : hand) {
            if(!isLegal(it, hearts, clubs, spades, diamonds)) {
                cout << "Player" <<player_id<<" discards " << it <<endl;
                discards.emplace_back(it);
                hand.erase(hand.begin() + pos_counter);
                break;
            }
            pos_counter++;
        }
    }
    return 'p';
}