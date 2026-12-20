#include <iostream>
#include "textUI.h"
#include "integrity.h"
#include <fstream>

using namespace std;

int main() {
    // Verify the integrity of the game files before starting the game
    if (!verifyGameIntegrity()) {
        cout << "Game integrity verification FAILED. Please check the game files." << endl;
        return 1; // Exit with an error code
    }
    runTextUI(); // Call the function to run the text user interface
    return 0;
}