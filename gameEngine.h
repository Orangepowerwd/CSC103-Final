//Main main logic
#ifndef GAMEENGINE_H
#define GAMEENGINE_H


#include <iostream>
#include <fstream>
#include <cstdlib> //From Gemini: crash and end game at anytime when needed
//From Gemini: delay using thread and chrono libraries
#include <thread>
#include <chrono>
#include <vector>
#include <cctype> // for tolower
#include "player.h"
#include "location.h"
#include "integrity.h"
using namespace std;

class GameEngine {
public:
    GameEngine();
    ~GameEngine();
    Player& getPlayer();
    bool isGameOver();
    vector<string> header(); 
    vector<string> loadMaps(); 
    vector<string> loadItemAscii();
    vector<string> getItemAscii(const string& itemName);
    vector<string> readBeginningStory();
    void delay(int seconds);
    void delay(double milliseconds);  
    void setCurrentLocation(int mapID);
    string getLocationName();
    string getLocationDescription();
    vector<string> getLocationDialogues();
    vector<string> processCommand(const string& command);
    vector<string> miniGameText();


private:
    Player player; //player object
    bool gameOver; //game over flag
    Location* currentLocation; //current location pointer
    string currentLocationName; //name of the current location
    int currentLocationID; //ID of the current location
    vector<Location*> locations; //all loaded locations
    vector<bool> visitedLocations; //track visited locations
    vector<string> itemAsciiNames; //names of items with ASCII art
    vector<vector<string>> itemAsciiArts; // ASCII art for items
    string locationDescription; //description of the current location
    vector<string> locationDialogues; //dialogues of the current location
    int numZeroCourage; //Amount of times courage zero and player insists
    int numNap; //Amount of continuous naps taken in a row, resets when moving to a new location
};

#endif