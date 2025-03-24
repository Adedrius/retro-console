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

bool EmulatorLauncher::init(const std::string& path) {
    // Check if emulator exists at provided path
    emulatorPath = path;
    
    // Basic validation of the emulator path
    if (emulatorPath.empty()) {
        setError("No emulator path specified");
        return false;
    }
    
    // Additional validation could be added here:
    // - Check if file exists
    // - Verify file permissions
    // - Validate emulator compatibility
    // - Load configuration settings
    
    initialized = true;
    return true;
}

void EmulatorLauncher::setError(const std::string& error) {
    lastError = error;
    // Could add additional error handling:
    // - Log the error
    // - Notify user interface
    // - Set error state
}

std::string EmulatorLauncher::getLastError() const {
    return lastError;
}

bool EmulatorLauncher::launchGame(const std::filesystem::path& romPath) {
    if (!initialized) {
        setError("Emulator not initialized");
        return false;
    }
    
    if (!validateRom(romPath)) {
        return false; // Error already set by validateRom
    }
    
    // Construct command to launch emulator with ROM
    std::string command;
    #ifdef _WIN32
        // Windows-specific command formatting
        command = "start \"\" \"" + emulatorPath + "\" \"" + romPath.string() + "\"";
    #else
        // Unix-like systems command formatting
        command = "\"" + emulatorPath + "\" \"" + romPath.string() + "\" &";
    #endif
    
    // Could add additional pre-launch steps:
    // - Verify emulator process isn't already running
    // - Set up logging for the session
    // - Configure emulator-specific parameters
    
    // Launch the emulator as a separate process
    int result = std::system(command.c_str());
    if (result != 0) {
        setError("Failed to launch emulator");
        return false;
    }
    
    return true;
}

bool EmulatorLauncher::validateRom(const std::filesystem::path& romPath) {
    // Basic ROM file validation
    if (!std::filesystem::exists(romPath)) {
        setError("ROM file does not exist: " + romPath.string());
        return false;
    }
    
    // Could add additional ROM validation:
    // - Check file size
    // - Validate ROM header
    // - Verify file permissions
    // - Check supported file formats
    // - Verify ROM compatibility with emulator
    
    return true;
}
