#include "emulator_launcher.h" //create this
#include <stdexcept>
#include <cstdlib>

EmulatorLauncher::EmulatorLauncher() {
    // Initialize member variables
    initialized = false;
    emulatorPath = "";
    lastError = "";
    
    // Could add more initialization here like:
    // - Default emulator settings
    // - Loading configuration
    // - Setting up logging
}

EmulatorLauncher::~EmulatorLauncher() {
    // Cleanup resources if needed
    // For example:
    // - Save configuration
    // - Close log files
    // - Cleanup temporary files
    // - Release any allocated memory
}
