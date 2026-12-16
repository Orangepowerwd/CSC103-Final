// Player object
#ifndef PLAYER_H
#define PLAYER_H
#include <vector>
#include <iostream>
#include "item.h"
using namespace std;

class Player {
public:
    Player();
    string getName();
    void setName(string name);
    void addItem(Item item, int amount);
private:
    int suspicion;
    int score;
    int courage;
    string name;
    vector<Item> inventory;
    vector<int> inventoryAmounts;
};


#endif