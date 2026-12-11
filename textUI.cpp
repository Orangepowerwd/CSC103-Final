// Terminal text user interface
#include "textUI.h"

void runTextUI() {
    cout << "Loading Text User Interface..." << endl;
    GameEngine engine; // Create an instance of GameEngine
    cout << "Welcome to the Text User Interface!" << endl;
    // Additional text UI logic can be implemented here
    cout << "Please enter your name: ";
    string playerName;
    cin >> playerName;
    engine.getPlayer().setName(playerName);
    cout << "Hello, " << engine.getPlayer().getName() << "! Let's start the game." << endl;
}