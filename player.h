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
    bool useItem(const string& itemName, string& stateText);
    int getSuspicion();
    void setSuspicion(int amount);
    int getScore();
    void setScore(int amount);
    int getCourage();
    void setCourage(int amount);
    vector<Item> getInventory();
    vector<int> getInventoryAmounts();

private:
    int suspicion;
    int score;
    int courage;
    string name;
    vector<Item> inventory;
    vector<int> inventoryAmounts;
};


#endif