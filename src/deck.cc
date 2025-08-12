#include "deck.h"
#include <vector>
#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>

#define CARDS_PER_PLAYER 13

using namespace std;

Deck::Deck() {

    Suit suits[4] = { SPADE, CLUB, DIAMOND, HEART};       //suits in a deck of cards
    Rank ranks[13] {
    ACE, TWO, THREE, FOUR, FIVE, SIX, SEVEN,     //ranks in a deck of cards
    EIGHT, NINE, TEN, JACK, QUEEN, KING
    };

    for(int i = 0; i < 4; i++) {
        // going through the 4 suits 
        for(int j = 0; j < 13; j++) {
            // going through the 13 ranks
            Card c{ranks[j], suits[i]};
            deck.emplace_back(c);
        }
    }
}

Deck::~Deck() {
    deck.clear();
}

void Deck::shuffleCards(int seed = -1) {
    if(seed == -1) {                            // if no seed is provided, makes a random seed
        seed = std::chrono::system_clock::now().time_since_epoch().count();
    }

    std::default_random_engine rng(seed);

    
	for ( int i = 0; i < 1000; i++ ) {
		std::shuffle( deck.begin(), deck.end(), rng );		
	}
}

void Deck::distribute(Player **players) {
    int counter = 0;                               // counts the players
    int i = 0;                                     // counts the cards 
    for(auto it : deck) {
        if(counter == CARDS_PER_PLAYER) {
            counter = 0;
            i++;
        }
        players[i]->setHand(it);
        counter++;
    }
    for(int i = 0; i < 4; i++) {
        cout<<"Player"<<i+1<<endl;
        players[i]->printHand();
        cout << endl;
    }
}

void Deck::printDeck() {
    int counter = 0;
    for(auto it : deck) {
        cout << it << " ";
        counter++;
        if(counter == CARDS_PER_PLAYER) {
            cout << endl;
            counter = 0;
        }
    }
}