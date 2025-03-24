/*
 * UI.cpp
 * This file implements the user interface for the retro gaming console.
 * It provides functionality for displaying game lists, handling user input,
 * and managing the console display.
 */

#include "ui.h"
#include <iostream>
#include <limits>
#include <cstdlib>

// Initialize UI with initialized flag set to false
UI::UI() : initialized(false) {}

/**
 * Destructor that ensures cleanup is performed when UI object is destroyed
 */
UI::~UI() {
    cleanup();
}

/**
 * Initializes the UI system
 * @return true if initialization was successful
 */
bool UI::init() {
    initialized = true;
    return true;
}

/**
 * Cleans up any resources used by the UI system
 * Sets initialized flag to false to prevent further UI operations
 */
void UI::cleanup() {
    initialized = false;
}

/**
 * Displays the list of available games and handles user selection
 * @param games Vector containing names of available games
 * @return Selected game index (0-based), or -1 if user chooses to exit or error occurs
 */
int UI::displayGameList(const std::vector<std::string>& games) {
    // Return -1 if UI is not initialized or no games are available
    if (!initialized || games.empty()) {
        return -1;
    }

    while (true) {
        clearScreen();
        std::cout << "=== Retro Gaming Console ===" << std::endl;
        std::cout << "Available Games:" << std::endl;
        
        // Display games with numbers
        for (size_t i = 0; i < games.size(); ++i) {
            std::cout << i + 1 << ". " << games[i] << std::endl;
        }
        
        std::cout << "\n0. Exit" << std::endl;
        std::cout << "\nEnter game number to play: ";
        
        int choice = getNumericInput(0, games.size());
        
        if (choice == 0) {
            return -1;  // Exit
        }
        
        return choice - 1;  // Convert to zero-based index
    }
}

/**
 * Displays an error message to the user and waits for acknowledgment
 * @param message The error message to display
 */
void UI::showError(const std::string& message) {
    std::cerr << "\nError: " << message << std::endl;
    std::cout << "Press Enter to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

/**
 * Gets and validates numeric input from the user within a specified range
 * @param min Minimum acceptable value
 * @param max Maximum acceptable value
 * @return Valid numeric input within the specified range
 */
int UI::getNumericInput(int min, int max) {
    int choice;
    while (true) {
        if (std::cin >> choice) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (choice >= min && choice <= max) {
                return choice;
            }
        } else {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        std::cout << "Please enter a number between " << min << " and " << max << ": ";
    }
}

/**
 * Clears the console screen using platform-specific commands
 * Uses 'cls' for Windows and 'clear' for Unix-based systems
 */
void UI::clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}
