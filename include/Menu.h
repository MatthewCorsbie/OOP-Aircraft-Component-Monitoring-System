#pragma once

#include <functional>
#include <istream>
#include <ostream>
#include <string>

#include "ComponentManager.h"

// The command-line menu (IF-01). It reads from an input stream and writes to
// an output stream instead of using std::cin/std::cout directly, so tests
// can drive it with prepared text.
class Menu {
public:
    Menu(ComponentManager& manager, std::istream& in, std::ostream& out);

    // Shows the menu and handles choices until the user picks 0 or input ends.
    void run();

private:
    void showOptions();
    void showStatusReport();
    void showComponentDetails();
    void addEngine();
    void addLandingGear();
    void recordOperatingHours();
    void recordMaintenance();
    void updateEngineReadings();
    void updateLandingGearReadings();
    void recordLandings();
    void recordOverhaul();
    void loadFromFile();

    // Input helpers. Each keeps asking until it gets a valid value (IF-03).
    // They return false only if the input has ended (e.g. Ctrl+D / end of file).
    bool readLine(const std::string& prompt, std::string& line);
    bool readNumber(const std::string& prompt, double& value);
    bool readWholeNumber(const std::string& prompt, int& value);

    // Asks for an ID and finds the component; prints a message and returns nullptr if not found.
    Component* askForComponent();

    // Runs an action that may throw. On error, prints the reason (nothing was changed).
    void attempt(const std::function<void()>& action, const std::string& id, const std::string& successMessage);

    ComponentManager& manager_;
    std::istream& in_;
    std::ostream& out_;
    bool inputEnded_ = false;
};
