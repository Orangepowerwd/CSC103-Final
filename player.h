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
    void addItem(Item item, int amount); //Adds an item to the player's inventory, or increases the amount if it already exists
    bool useItem(const string& itemName, string& stateText); //Uses an item from the player's inventory, changing its state and returning the appropriate state text
    int getSuspicion();
    void setSuspicion(int amount);
    int getScore();
    void setScore(int amount);
    int getCourage();
    void setCourage(int amount);
    vector<Item> getInventory();
    vector<int> getInventoryAmounts();

private:
    int suspicion; //Watch your back
    int score; //Mini games score
    int courage; //Can we continue
    string name; 
    vector<Item> inventory;
    vector<int> inventoryAmounts;
};


#endif