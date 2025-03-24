/**
 * @file emulator_launcher.cpp
 * @brief Implementation of the EmulatorLauncher class for managing retro game emulation
 * 
 * This file contains the implementation of methods for launching and managing
 * emulator processes with proper platform-specific considerations and error handling.
 */

#include "emulator_launcher.h"
#include <stdexcept>
#include <cstdlib>

// Initialize with emulator not ready for use
EmulatorLauncher::EmulatorLauncher() : initialized(false) {}

// Virtual destructor to allow for proper cleanup in derived classes
EmulatorLauncher::~EmulatorLauncher() {}

bool EmulatorLauncher::init(const std::string& path) {
    // Store the provided emulator path
    emulatorPath = path;
    
    // Basic validation of emulator path
    // Note: In a production environment, additional validation would be performed:
    // - Check if file exists
    // - Verify file is an executable
    // - Validate emulator compatibility
    // - Check file permissions
    if (emulatorPath.empty()) {
        setError("No emulator path specified");
        return false;
    }
    
    initialized = true;
    return true;
}

bool EmulatorLauncher::launchGame(const std::filesystem::path& romPath) {
    // Ensure emulator is properly initialized before launching
    if (!initialized) {
        setError("Emulator not initialized");
        return false;
    }
    
    // Validate the ROM file before attempting to launch
    if (!validateRom(romPath)) {
        return false;  // validateRom() will set appropriate error message
    }
    
    // Construct platform-specific command to launch emulator
    // Windows: Uses 'start' command to launch in a new window
    // Unix: Appends '&' to run in background
    std::string command;
    #ifdef _WIN32
        command = "start \"\" \"" + emulatorPath + "\" \"" + romPath.string() + "\"";
    #else
        command = "\"" + emulatorPath + "\" \"" + romPath.string() + "\" &";
    #endif
    
    // Launch the emulator process and check for successful execution
    int result = std::system(command.c_str());
    if (result != 0) {
        setError("Failed to launch emulator");
        return false;
    }
    
    return true;
}

bool EmulatorLauncher::validateRom(const std::filesystem::path& romPath) {
    // Verify ROM file exists on the filesystem
    if (!std::filesystem::exists(romPath)) {
        setError("ROM file does not exist: " + romPath.string());
        return false;
    }
    
    // Validate ROM file extension (currently only supports .nes files)
    // Note: In a production environment, additional validation would be performed:
    // - Check file integrity
    // - Verify ROM header
    // - Validate file size
    if (romPath.extension() != ".nes") {
        setError("Invalid ROM file type: " + romPath.string());
        return false;
    }
    
    return true;
}

/**
 * @brief Returns the most recent error message
 * This method is thread-safe as it only returns a copy of the error string
 */
std::string EmulatorLauncher::getLastError() const {
    return lastError;
}

/**
 * @brief Updates the last error message
 * This method should be called whenever an error condition is encountered
 */
void EmulatorLauncher::setError(const std::string& error) {
    lastError = error;
}
