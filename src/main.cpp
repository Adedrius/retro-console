#include <iostream>
#include <filesystem>
#include <vector>
#include "ui.h"
#include "emulator_launcher.h"

namespace fs = std::filesystem;

std::vector<std::string> scanForRoms(const fs::path& gamesDir) {
    std::vector<std::string> roms;
    
    if (!fs::exists(gamesDir)) {
        fs::create_directory(gamesDir);
        return roms;
    }

    for (const auto& entry : fs::directory_iterator(gamesDir)) {
        if (entry.path().extension() == ".nes") {
            roms.push_back(entry.path().filename().string());
        }
    }
    
    return roms;
}

int main() {
    UI ui;
    if (!ui.init()) {
        std::cerr << "Failed to initialize UI" << std::endl;
        return 1;
    }

    EmulatorLauncher emulator;
    if (!emulator.init("nestopia")) {  // Assuming nestopia is in PATH
        ui.showError("Failed to initialize emulator: " + emulator.getLastError());
        return 1;
    }

    fs::path exePath = fs::current_path();
    fs::path projectRoot = exePath.parent_path(); // Go up from build directory
    fs::path gamesDir = projectRoot / "games";
    auto roms = scanForRoms(gamesDir);

    if (roms.empty()) {
        ui.showError("No ROM files found in games directory. Please add some .nes files.");
        return 1;
    }
