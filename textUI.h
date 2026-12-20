// Terminal text user interface
#ifndef TEXTUI_H
#define TEXTUI_H

#include <iostream>
#include <fstream>
#include "gameEngine.h"


using namespace std;
void runTextUI();
void readText(const vector<string>& text, GameEngine& engine, double delayTime = 0.0);
void readHeader(const vector<string>& text, GameEngine& engine);
#endif