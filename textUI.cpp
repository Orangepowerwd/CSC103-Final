// Terminal text user interface
#include "textUI.h"

//From Gemini: delay using thread and chrono libraries

void readText(const vector<string>& text, GameEngine& engine, double delayTime) {
    for (int i = 0; i < text.size(); i++) {
        cout << text[i] << endl;
        engine.delay(delayTime * 1000); // Delay in milliseconds
    }
}

// Display the header information for the player and current location
void readHeader(const vector<string>& text, GameEngine& engine) {
    cout << text[0] << endl;
    cout << text[1] << endl;
    cout << text[2] << endl;
    cout << "[" << text[3] << "]" << "[" << text[4] << "]" << "[" << text[5] << "]" << endl;
    cout << text[6] << endl;
}

// Main function to run the text user interface
void runTextUI() {
    cout << "Loading Text User Interface..." << endl;
    GameEngine engine; // Create an instance of GameEngine
    cout << "Welcome to the Text User Interface!" << endl;
    // Additional text UI logic can be implemented here
    cout << "Please enter your name: ";
    string playerName;
    cin >> playerName;
    engine.getPlayer().setName(playerName);
    engine.delay(500.0); // Delay for 500 milliseconds
    cout << "Hello, " << engine.getPlayer().getName() << "! Let's start the game." << endl; 
    readText(engine.loadMaps(), engine); // Load maps for the game
    readText(engine.loadItemAscii(), engine); // Load item ASCII art
    cout << endl;
    engine.delay(500.0); // Delay for 500 milliseconds
    readText(engine.readBeginningStory(), engine, 2.0); // Read the beginning story
    engine.delay(500.0); // Delay for 500 milliseconds
    cout << endl;
    engine.setCurrentLocation(0); // Set the current location to the first map
    readHeader(engine.header(), engine); // Display the header information
    readText(engine.getLocationDialogues(), engine);
    if(!engine.getLocationDescription().empty()) {
        engine.delay(500.0); // Delay for 500 milliseconds
    }
    string command;
    while (!engine.isGameOver()) { //Main game loop, runs until the game is over
        cout << "Enter a command: ";
        cin >> command;
        cout << endl;
        readText(engine.processCommand(command), engine); //Sends the command to the game engine and reads the output
        if (!engine.isGameOver()) {
            cout << endl;
            readHeader(engine.header(), engine); // Display the header information
            vector<string> mg = engine.miniGameText();
            if(!mg.empty()) {
                readText(mg, engine);
            }
        }
    }
    

}
