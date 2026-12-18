#ifndef ITEM_H
#define ITEM_H

#include <iostream>
#include <string>
using namespace std;

class Item {
public:
    Item(string name, string description, bool canPickup = true, bool canUse = false, string state0Text = "", string state1Text = "");
    string getName();
    string getDescription();
    bool getCanPickup();
    bool getCanUse();
    bool getIsUsing();
    string getState0Text();
    string getState1Text();
    string getStateText();
    void changeState();
private:
    string name;
    string description;
    bool canPickup;
    bool canUse;
    bool isUsing;
    string state0Text;
    string state1Text;
};

#endif