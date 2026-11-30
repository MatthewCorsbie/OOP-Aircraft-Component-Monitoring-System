#include "Menu.h"

#include <exception>
#include <memory>

#include "Engine.h"
#include "LandingGear.h"
#include "Validation.h"
#include "XmlDataProvider.h"

Menu::Menu(ComponentManager& manager, std::istream& in, std::ostream& out) : manager_(manager), in_(in), out_(out) {}

void Menu::run() {
    out_ << "Aircraft Component Monitoring System (prototype - advisory use only)\n";
    while (true) {
        showOptions();
        int choice = -1;
        if (!readWholeNumber("Choose an option: ", choice)) {
            out_ << "\nInput ended - exiting.\n";
            return;
        }
        switch (choice) {
            case 0: out_ << "Goodbye.\n"; return;
            case 1: showStatusReport(); break;
            case 2: showComponentDetails(); break;
            case 3: addEngine(); break;
            case 4: addLandingGear(); break;
            case 5: recordOperatingHours(); break;
            case 6: recordMaintenance(); break;
            case 7: updateEngineReadings(); break;
            case 8: updateLandingGearReadings(); break;
            case 9: recordLandings(); break;
            case 10: recordOverhaul(); break;
            case 11: loadFromFile(); break;
            default: out_ << "Please choose a number from 0 to 11.\n"; break;
        }
        if (inputEnded_) {
            out_ << "\nInput ended - exiting.\n";
            return;
        }
    }
}

void Menu::showOptions() {
    out_ << "\n"
            " 1  Show fleet status report      7  Update engine readings\n"
            " 2  Show component details        8  Update landing gear readings\n"
            " 3  Add engine                    9  Record landings\n"
            " 4  Add landing gear             10  Record landing gear overhaul\n"
            " 5  Record operating hours       11  Load components from XML file\n"
            " 6  Record maintenance            0  Exit\n";
}

// ---------------------------------------------------------------- input helpers

bool Menu::readLine(const std::string& prompt, std::string& line) {
    out_ << prompt;
    if (!std::getline(in_, line)) {
        inputEnded_ = true;
        return false;
    }
    line = trim(line);  // also removes '\r' from Windows line endings
    return true;
}

bool Menu::readNumber(const std::string& prompt, double& value) {
    std::string line;
    while (readLine(prompt, line)) {
        try {
            value = parseNumber(line);
            return true;
        } catch (const std::invalid_argument& error) {
            out_ << "  " << error.what() << " - please try again.\n";
        }
    }
    return false;
}

bool Menu::readWholeNumber(const std::string& prompt, int& value) {
    std::string line;
    while (readLine(prompt, line)) {
        try {
            value = parseWholeNumber(line);
            return true;
        } catch (const std::invalid_argument& error) {
            out_ << "  " << error.what() << " - please try again.\n";
        }
    }
    return false;
}

Component* Menu::askForComponent() {
    std::string id;
    if (!readLine("Component ID: ", id)) {
        return nullptr;
    }
    Component* component = manager_.findComponent(id);
    if (component == nullptr) {
        out_ << "No component with ID '" << id << "'.\n";
    }
    return component;
}

void Menu::attempt(const std::function<void()>& action, const std::string& id, const std::string& successMessage) {
    try {
        action();
        const Component* component = manager_.findComponent(id);
        out_ << successMessage;
        if (component != nullptr) {
            out_ << " " << id << " status is now " << component->getStatus() << ".";
        }
        out_ << "\n";
    } catch (const std::exception& error) {
        out_ << "Error: " << error.what() << ". No changes were made.\n";
    }
}

// ---------------------------------------------------------------- menu actions

void Menu::showStatusReport() { manager_.printStatusReport(out_); }

void Menu::showComponentDetails() {
    const Component* component = askForComponent();
    if (component == nullptr) {
        return;
    }
    out_ << "-----------------------------------------------------\n";
    component->printDetails(out_);  // polymorphic: Engine or LandingGear version
    out_ << "  Status:                  " << component->getStatus() << "\n";
    for (const Issue& issue : component->getIssues()) {
        out_ << "    - " << issue.message << "\n";
    }
}

void Menu::addEngine() {
    std::string id;
    std::string name;
    double interval = 0.0;
    double hours = 0.0;
    if (!readLine("New engine ID (e.g. ENG-004): ", id) || !readLine("Name: ", name) ||
        !readNumber("Maintenance interval (hours): ", interval) || !readNumber("Hours since maintenance: ", hours)) {
        return;
    }
    attempt([&] { manager_.addComponent(std::make_unique<Engine>(id, name, interval, hours)); }, id, "Engine added.");
}

void Menu::addLandingGear() {
    std::string id;
    std::string name;
    double interval = 0.0;
    double hours = 0.0;
    int limit = 0;
    int cycles = 0;
    if (!readLine("New landing gear ID (e.g. LDG-004): ", id) || !readLine("Name: ", name) ||
        !readNumber("Maintenance interval (hours): ", interval) || !readNumber("Hours since maintenance: ", hours) ||
        !readWholeNumber("Cycle limit (landings between overhauls): ", limit) ||
        !readWholeNumber("Cycles since overhaul: ", cycles)) {
        return;
    }
    attempt([&] { manager_.addComponent(std::make_unique<LandingGear>(id, name, interval, hours, limit, cycles)); },
            id, "Landing gear added.");
}

void Menu::recordOperatingHours() {
    Component* component = askForComponent();
    double hours = 0.0;
    if (component == nullptr || !readNumber("Hours flown (up to 24): ", hours)) {
        return;
    }
    // Works for ANY component type - addOperatingHours is common behaviour.
    attempt([&] { component->addOperatingHours(hours); }, component->getId(), "Hours recorded.");
}

void Menu::recordMaintenance() {
    Component* component = askForComponent();
    if (component != nullptr) {
        attempt([&] { component->recordMaintenance(); }, component->getId(), "Maintenance recorded.");
    }
}

void Menu::updateEngineReadings() {
    Component* component = askForComponent();
    if (component == nullptr) {
        return;
    }
    // Readings only make sense for an engine, so check the real type (FR-13).
    auto* engine = dynamic_cast<Engine*>(component);
    if (engine == nullptr) {
        out_ << component->getId() << " is not an Engine (it is a " << component->getType() << ").\n";
        return;
    }
    double egt = 0.0;
    double oil = 0.0;
    double vibration = 0.0;
    if (!readNumber("EGT (C): ", egt) || !readNumber("Oil pressure (psi): ", oil) ||
        !readNumber("Vibration (ips): ", vibration)) {
        return;
    }
    attempt([&] { engine->updateReadings(egt, oil, vibration); }, engine->getId(), "Readings updated.");
}

void Menu::updateLandingGearReadings() {
    Component* component = askForComponent();
    if (component == nullptr) {
        return;
    }
    auto* gear = dynamic_cast<LandingGear*>(component);
    if (gear == nullptr) {
        out_ << component->getId() << " is not a Landing Gear (it is an " << component->getType() << ").\n";
        return;
    }
    double brakeWear = 0.0;
    double tyrePressure = 0.0;
    if (!readNumber("Brake wear (%): ", brakeWear) || !readNumber("Tyre pressure (psi): ", tyrePressure)) {
        return;
    }
    attempt([&] { gear->updateReadings(brakeWear, tyrePressure); }, gear->getId(), "Readings updated.");
}

void Menu::recordLandings() {
    Component* component = askForComponent();
    if (component == nullptr) {
        return;
    }
    auto* gear = dynamic_cast<LandingGear*>(component);
    if (gear == nullptr) {
        out_ << component->getId() << " is not a Landing Gear (it is an " << component->getType() << ").\n";
        return;
    }
    int landings = 0;
    if (readWholeNumber("Number of landings (1-100): ", landings)) {
        attempt([&] { gear->recordLandings(landings); }, gear->getId(), "Landings recorded.");
    }
}

void Menu::recordOverhaul() {
    Component* component = askForComponent();
    if (component == nullptr) {
        return;
    }
    auto* gear = dynamic_cast<LandingGear*>(component);
    if (gear == nullptr) {
        out_ << component->getId() << " is not a Landing Gear (it is an " << component->getType() << ").\n";
        return;
    }
    attempt([&] { gear->recordOverhaul(); }, gear->getId(), "Overhaul recorded.");
}

void Menu::loadFromFile() {
    std::string filename;
    if (!readLine("XML file name: ", filename)) {
        return;
    }
    try {
        XmlDataProvider provider(filename);
        DataProvider& source = provider;  // used only through the interface
        manager_.replaceAll(source.loadComponents());
        out_ << "Loaded " << manager_.count() << " components from " << filename << ".\n";
    } catch (const std::exception& error) {
        out_ << "Could not load file: " << error.what() << ". The existing components were kept.\n";
    }
}
