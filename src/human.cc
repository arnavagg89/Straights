#include "human.h"
#include <iostream>

using namespace std;

Human::Human(int id) {
    player_id = id;
    player_type = 'h';
    round_score = 0;
}

Human::~Human() {
    hand.clear();
    discards.clear();
}

Human::Human(Player* h) {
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

void Human::getCommand() {
    string str;
    do {
        cin >> str;
        if(str == "play" || str == "PLAY") {
            command = PLAY;
            cin >> c;
            break;
        } else if(str == "discard" || str == "DISCARD") {
            command = DISCARD;
            cin >> c;
            break;
        } else if(str == "deck" || str == "DECK") {
            command = DECK;
            break;
        } else if(str == "quit" || str == "QUIT") {
            command = QUIT;
            break;
        } else if(str == "ragequit" || str == "RAGEQUIT") {
            command = RAGEQUIT;
            break;
        } else {
            cout << "Incorrect input. Make command: play, discard, deck, quit, ragequit" <<endl;
        }
    }while(true);               // breaks from loop only when a valid command is recieved 
}

int Human::playLegal(bool hearts[13], bool clubs[13] , bool spades[13] , bool diamonds[13]) {
    int pos_counter = 0;                // keeps a count of the position of a card in the vector. used to erase the postion from vector

    bool exists = false;                // checks if the card exists in hand 

    exists = findCard(c.getRank(), c.getSuit());

    if(exists == false) {
        cout<<"You can only play cards from your hand. Make a new command" <<endl;
        return -1;
    }
    
    bool spade7 = false;                // checks if the player as 7S
    spade7 = findCard(SEVEN,SPADE);                 

    if(isLegal(c, hearts, clubs, spades, diamonds)) {       // checks if the card is a legal play move
        if(spade7 == true && !(c == Card(SEVEN, SPADE))) {
            cout<<"First player must play 7S." <<endl;
            c = Card(SEVEN, SPADE);
        }
        cout << "Player" <<player_id<<" plays " << c <<endl;
        if(c.getSuit() == HEART) {
            hearts[c.getPoint() - 1] = true;
        }
        if(c.getSuit() == CLUB) {
            clubs[c.getPoint() - 1] = true;
        }
        if(c.getSuit() == DIAMOND) {
            diamonds[c.getPoint() - 1] = true;
        }
        if(c.getSuit() == SPADE) {
            spades[c.getPoint() - 1] = true;
        }

        for(auto it : hand) {
            if(it == c) {
                break;
            }
            pos_counter++;
        }
        hand.erase(hand.begin() + pos_counter);             // erases the card from the hand vector 
    } else {
        cout<<"Card is not a Legal Move. Make a new Command" <<endl;
        return -1;
    }
    return 0;
}

int Human::playDiscard(bool hearts[13], bool clubs[13] , bool spades[13] , bool diamonds[13]) {
    for(auto it : hand) {
        if(isLegal(it, hearts, clubs, spades, diamonds)) {      // checks if we are trying to discard a legal move 
            cout<< "You cannot discard if you have at least one legal move. Make a new command" <<endl;
            return - 1;
        }
    }

    bool exists = false;

    exists = findCard(c.getRank(), c.getSuit());

    if(exists == false) {
        cout<<"Discard a card from hand." <<endl;
        return -1;
    }

    int pos_counter = 0;
    cout << "Player" <<player_id<<" discards " << c <<endl;
    discards.emplace_back(c);
    
    for(auto it : hand) {
        if(it == c) {
            break;
        }
        pos_counter++;
    }
    hand.erase(hand.begin() + pos_counter);             // erases the card from the hand 
    return 0;
}
char Human::makePlay(bool hearts[13], bool clubs[13] , bool spades[13] , bool diamonds[13]) {
    failed:
    getCommand();
    int success = 0;
    switch (command)
    {
    case PLAY:
        success = playLegal(hearts, clubs, spades, diamonds);
        if(success == -1) {
            goto failed;
        }
        return 'p';
    case DISCARD:
        success = playDiscard(hearts, clubs, spades, diamonds);
        if(success == -1) {
            goto failed;
        }
        return 'p';
    case DECK:
        return 'd';
    case RAGEQUIT:
        return 'r';
    case QUIT:
        return 'q';
    }
    return 'p';
}