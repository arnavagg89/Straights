#include<iostream>
#include "game.h"
#include"gameround.h"
using namespace std;

int main(int argc, char *argv[]) {
    Game game;
    game.setSeed(argc, argv);
    game.playGame();
    return 0;
}