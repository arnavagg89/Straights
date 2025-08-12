#include "player.h"
#include <iostream>

using namespace std;

void Player::reset() {
    round_score = 0;
    hand.clear();
    discards.clear();
}

std::vector<Card> Player::getHand() { 
    return hand;
} 

std::vector<Card> Player::getDiscards() { 
    return discards;
} 

char Player::getType() { 
    return player_type;
} 

int Player::getPlayerScore() {
    round_score = 0;
    for(auto it : discards) {
        round_score += it.getPoint();
    }
    return round_score;
}

int Player::getId() {
    return player_id;
}

void Player::setHand(Card c) {
    hand.emplace_back(c);
}

void Player::printHand() {
    for(auto it : hand) {
        cout << it <<" ";
    }
}

void Player::printDiscards() {
    for(auto it : discards) {
        cout << it <<" ";

    }
}

bool Player::findCard(Rank r, Suit s) {
    for(auto it : hand) {
        if(it.getSuit() == s && it.getRank() == r) {
            return true;
        } 
    }
    return false;
}

bool Player::isLegal(Card c, bool hearts[13], bool clubs[13] , bool spades[13] , bool diamonds[13]) {
    if(c.getRank() == SEVEN) {
        return true;
    }

    if(c.getSuit() == HEART) {
        if(c.getRank() == ACE) {
            if(hearts[c.getPoint()]) {
                return true;
            }
        } else if(c.getRank() == KING) {
            if(hearts[c.getPoint() - 2]) {
                return true;
            }
        } else if(hearts[c.getPoint()] || hearts[c.getPoint() - 2]) {
            return true;
        }
    }

    if(c.getSuit() == CLUB) {
        if(c.getRank() == ACE) {
            if(clubs[c.getPoint()]) {
                return true;
            }
        } else if(c.getRank() == KING) {
            if(clubs[c.getPoint() - 2]) {
                return true;
            }
        } else if(clubs[c.getPoint()] || clubs[c.getPoint() - 2]) {
            return true;
        }
    }

    if(c.getSuit() == DIAMOND) {
        if(c.getRank() == ACE) {
            if(diamonds[c.getPoint()]) {
                return true;
            }
        } else if(c.getRank() == KING) {
            if(diamonds[c.getPoint() - 2]) {
                return true;
            }
        } else if(diamonds[c.getPoint()] || diamonds[c.getPoint() - 2]) {
            return true;
        }
    }

    if(c.getSuit() == SPADE) {
        if(c.getRank() == ACE) {
            if(spades[c.getPoint()]) {
                return true;
            }
        } else if(c.getRank() == KING) {
            if(spades[c.getPoint() - 2]) {
                return true;
            }
        } else if(spades[c.getPoint()] || spades[c.getPoint() - 2]) {
            return true;
        }
    }
    return false;
}

void Player::getLegalMoves(bool hearts[13], bool clubs[13] , bool spades[13] , bool diamonds[13]) { 
    bool spade7 = false;
    for(auto it : hand) {
        if(it == Card(SEVEN, SPADE)) {
        spade7 = true;
        }   
    }
    
    for(auto it : hand) {
        if(spade7 == true && !(it == Card(SEVEN, SPADE))) {
            continue;
        }
        if(isLegal(it, hearts, clubs, spades, diamonds)) {
            cout << it << " ";
        }
    }
}

