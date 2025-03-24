#ifndef EMULATOR_LAUNCHER_H
#define EMULATOR_LAUNCHER_H

#include <string>
#include <filesystem>

/**
 * @class EmulatorLauncher
 * @brief Manages the launching and execution of retro game emulators
 * 
 * This class handles the initialization of emulators, validation of ROM files,
 * and management of emulator processes. It provides platform-independent launching
 * of emulator applications with specified ROM files.
 */
class EmulatorLauncher {
public:
    /**
     * @brief Constructs a new EmulatorLauncher instance
     */
    EmulatorLauncher();

    /**
     * @brief Destroys the EmulatorLauncher instance
     */
    ~EmulatorLauncher();

    /**
     * @brief Initializes the emulator with a specified path
     * @param path Path to the emulator executable
     * @return true if initialization succeeds, false otherwise
     */
    bool init(const std::string& path);

    /**
     * @brief Launches a game ROM using the initialized emulator
     * @param romPath Path to the ROM file
     * @return true if launch succeeds, false otherwise
     */
    bool launchGame(const std::filesystem::path& romPath);

    /**
     * @brief Retrieves the last error message
     * @return String containing the last error message
     */
    std::string getLastError() const;

private:
    /**
     * @brief Validates a ROM file path and format
     * @param romPath Path to the ROM file to validate
     * @return true if ROM is valid, false otherwise
     */
    bool validateRom(const std::filesystem::path& romPath);

    /**
     * @brief Sets the last error message
     * @param error Error message to store
     */
    void setError(const std::string& error);

    bool initialized;      ///< Flag indicating if emulator is initialized
    std::string emulatorPath;  ///< Path to the emulator executable
    std::string lastError;     ///< Last error message
};

#endif // EMULATOR_LAUNCHER_H
