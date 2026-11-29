#include "Engine.h"

#include "Validation.h"

Engine::Engine(const std::string& id, const std::string& name, double maintenanceIntervalHours,
               double hoursSinceMaintenance)
    : Component(id, name, maintenanceIntervalHours, hoursSinceMaintenance) {}

void Engine::updateReadings(double egt, double oilPressure, double vibration) {
    // Validate everything before changing anything (DAT-02).
    requireInRange(egt, -60.0, 1200.0, "EGT");
    requireInRange(oilPressure, 0.0, 200.0, "oil pressure");
    requireInRange(vibration, 0.0, 10.0, "vibration");
    egt_ = egt;
    oilPressure_ = oilPressure;
    vibration_ = vibration;
    hasReadings_ = true;
}

void Engine::checkTypeSpecificIssues(std::vector<Issue>& issues) const {
    if (!hasReadings_) {
        // No data means we cannot say it is healthy (SAF-01).
        issues.push_back({Status::Unknown, "no engine readings recorded"});
        return;
    }
    if (egt_ >= EGT_LIMIT) {
        issues.push_back({Status::MaintenanceRequired, "EGT at or above 950 C"});
    } else if (egt_ >= EGT_ADVISORY) {
        issues.push_back({Status::Advisory, "EGT at or above 900 C"});
    }
    if (oilPressure_ < OIL_LIMIT) {
        issues.push_back({Status::MaintenanceRequired, "oil pressure below 25 psi"});
    } else if (oilPressure_ < OIL_ADVISORY) {
        issues.push_back({Status::Advisory, "oil pressure below 30 psi"});
    }
    if (vibration_ >= VIBRATION_LIMIT) {
        issues.push_back({Status::MaintenanceRequired, "vibration at or above 1.5 ips"});
    } else if (vibration_ >= VIBRATION_ADVISORY) {
        issues.push_back({Status::Advisory, "vibration at or above 1.0 ips"});
    }
}

void Engine::printDetails(std::ostream& out) const {
    Component::printDetails(out);  // reuse the base-class, then add engine data
    if (hasReadings_) {
        out << "  EGT:                     " << egt_ << " C\n"
            << "  Oil pressure:            " << oilPressure_ << " psi\n"
            << "  Vibration:               " << vibration_ << " ips\n";
    } else {
        out << "  Readings:                none recorded\n";
    }
}
