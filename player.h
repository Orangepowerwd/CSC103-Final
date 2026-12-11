// Player object
#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
using namespace std;

class Player {
public:
    Player();
    string getName();
    void setName(string name);
private:
    int suspicion;
    int score;
    int courage;
    string name;
};


#endif