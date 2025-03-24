#include "ui.h"
#include <iostream>
#include <limits>
#include <cstdlib>

UI::UI() : initialized(false) {}

UI::~UI() {
    cleanup();
}

bool UI::init() {
    initialized = true;
    return true;
}

void UI::cleanup() {
    initialized = false;
}

int UI::displayGameList(const std::vector<std::string>& games) {

       // Implement logic to see if there are any games, return int based on that
       // Display the available games ready to play
       // Implement logic so the user can choose which game to play, or if they want to exit

        return 0; // placeholder
 }

void UI::showError(const std::string& message) {
   // Do error handling and print any errors
}

int UI::getNumericInput(int min, int max) {
    // Implement logic to ensure right input and user picks a valid game
    return 0; // placeholder
}

void UI::clearScreen() {

}
