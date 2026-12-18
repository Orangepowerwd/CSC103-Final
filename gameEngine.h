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
using namespace std;

class GameEngine {
public:
    GameEngine();
    ~GameEngine();
    Player& getPlayer();
    bool isGameOver();
    vector<string> header(); 
    vector<string> loadMaps(); 
    vector<string> readBeginningStory();
    void delay(int seconds);
    void delay(double milliseconds);  
    void setCurrentLocation(int mapID);
    string getLocationName();
    string getLocationDescription();
    vector<string> processCommand(const string& command);
    vector<string> miniGameText();


private:
    Player player;
    bool gameOver;
    Location* currentLocation;
    string currentLocationName;
    int currentLocationID;
    vector<Location*> locations;
    vector<bool> visitedLocations;
    string locationDescription;
    int numZeroCourage;
};

#endif