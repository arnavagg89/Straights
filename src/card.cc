#include "card.h"
#include<string>
#include<iostream>
#include <assert.h>
#include <cstring>

using namespace std;

Card::Card(Rank r, Suit s) {
    suit = s;
    rank = r;
}

void Card::setSuit(Suit s) {
    suit = s;
}

void Card::setRank(Rank r) {
    rank = r;
}

Suit Card::getSuit() const {
    return suit;
}

Rank Card::getRank() const {
    return rank;
}

int Card::getPoint() const {
    return (rank + 1);
}

bool operator==(const Card &a, const Card &b) {
    return ((a.getRank() == b.getRank()) && (a.getSuit() == b.getSuit()));
} 

ostream &operator<<(ostream &out, const Card &c) {
	string ranks[RANK_COUNT] = { "A", "2", "3", "4", "5", "6",
		"7", "8", "9", "10", "J", "Q", "K" };
    
    string suits[SUIT_COUNT] = { "S", "C", "D", "H" };

	out << ranks[c.getRank()] << suits[c.getSuit()];

	return out;
}

istream &operator>>(istream &in, Card &card) {
    string suit_list = "SCDH", rank_list = "A234567891JQK";
    bool input = false;

    do {
    string str;
    in >> str;
    assert(!in.fail());
    char s = str[str.length() - 1];
    char r = str[0];
    s = toupper(s);
        if(suit_list.find(s) == string::npos) {             // if suit is not valid
            cout<< "Enter a valid Card"<< endl;
            input = false;
            continue;
        } else {
            card.setSuit((Suit)suit_list.find(s));   
            input = true;
        }

        if(rank_list.find(r) == string::npos) {             // if rank is not valid
            cout<< "Enter a valid Card"<< endl;
            input = false;
            continue;
        } else {
            if(r == '1') {
                char r2 = str[1];
                if(r2 != '0') {
                    cout<< "Enter a valid rank"<< endl;
                    input = false;
                } else {
                    card.setRank((Rank)rank_list.find(r));   
                    input = true;
                }
            } else {
                card.setRank((Rank)rank_list.find(r));   
                input = true;
            }
        }
    }while(input == false);

    return in;
}
