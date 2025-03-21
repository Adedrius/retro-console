#ifndef EMULATOR_LAUNCHER_H
#define EMULATOR_LAUNCHER_H

#include <string>
#include <filesystem>

class EmulatorLauncher {
public:
    EmulatorLauncher();
    ~EmulatorLauncher();

    bool init(const std::string& path);
    bool launchGame(const std::filesystem::path& romPath);
    std::string getLastError() const;

private:
    bool validateRom(const std::filesystem::path& romPath);
    void setError(const std::string& error);

    bool initialized;
    std::string emulatorPath;
    std::string lastError;
};

#endif // EMULATOR_LAUNCHER_H
