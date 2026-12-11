//Main main logic
#ifndef GAMEENGINE_H
#define GAMEENGINE_H


#include <iostream>
#include "player.h"
using namespace std;

class GameEngine {
public:
    GameEngine();
    Player& getPlayer();
    bool gameOver();                                                                                                                                                
private:
    Player player;
    bool gameOver;
};

#endif