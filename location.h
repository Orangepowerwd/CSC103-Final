// Load a location from map file
#ifndef LOCATION_H
#define LOCATION_H

#include <iostream>
#include <fstream>
#include <vector>
#include "item.h"

using namespace std;

class Location {
public:
    Location(int id);
    string getName();
    string getDescription();
    vector<string> getRequiredItems();
    vector<string> getRequiredItemDialogues();
    vector<int> getRequiredItemAmounts();
    bool canNap();
    int getMinigame();
    vector<string> getDialogues();
    vector<Item> getItems();
    vector<int> getItemAmounts();
    vector<vector<string>> getItemDialogues();
    vector<string> getExits();
    vector<int> getExitLocations();
    void takeItem(int index, int amount);
    void setMinigameCompleted(bool completed);
    bool isMinigameCompleted();
private:
    string name; //location name
    string description; //place description
    vector<string> requiredItems; //what needs to exit
    vector<string> requiredItemDialogues; //tell player what is missing
    vector<int> requiredItemAmounts; //how many of each item is needed
    bool nap; //can we sleep zzz?
    int minigame;//minigame id -1 for none
    bool minigameCompleted; //has the minigame been completed
    vector<string> dialogues; //short dialogue when enter the location
    vector<Item> items; //items in the location
    vector<int> itemAmounts; //how many of each item is in the location
    vector<vector<string>> itemDialogues; //what the player sees when they pick up an item
    vector<string> exits; //exits commands
    vector<int> exitLocations; //where the exits lead
    //Store item information for loading items from file
    string itemName; 
    string itemDescription;
    string state0Text;
    string state1Text;
    string itemDialogue;

};

#endif