#include "LandingGear.h"

#include <stdexcept>

#include "Validation.h"

LandingGear::LandingGear(const std::string& id, const std::string& name, double maintenanceIntervalHours,
                         double hoursSinceMaintenance, int cycleLimit, int cyclesSinceOverhaul)
    : Component(id, name, maintenanceIntervalHours, hoursSinceMaintenance),
      cycleLimit_(cycleLimit),
      cyclesSinceOverhaul_(cyclesSinceOverhaul) {
    if (cycleLimit < 1 || cycleLimit > MAX_CYCLES) {
        throw std::invalid_argument("cycle limit must be between 1 and 100000");
    }
    if (cyclesSinceOverhaul < 0 || cyclesSinceOverhaul > MAX_CYCLES) {
        throw std::invalid_argument("cycles since overhaul must be between 0 and 100000");
    }
}

void LandingGear::updateReadings(double brakeWear, double tyrePressure) {
    requireInRange(brakeWear, 0.0, 100.0, "brake wear");
    requireInRange(tyrePressure, 0.0, 400.0, "tyre pressure");
    brakeWear_ = brakeWear;
    tyrePressure_ = tyrePressure;
    hasReadings_ = true;
}

void LandingGear::recordLandings(int landings) {
    if (landings < 1 || landings > MAX_LANDINGS_PER_ENTRY) {
        throw std::invalid_argument("landings must be between 1 and 100");
    }
    if (cyclesSinceOverhaul_ + landings > MAX_CYCLES) {
        throw std::invalid_argument("cycles would exceed the maximum of 100000");
    }
    cyclesSinceOverhaul_ += landings;
}

void LandingGear::recordOverhaul() { cyclesSinceOverhaul_ = 0; }

void LandingGear::checkTypeSpecificIssues(std::vector<Issue>& issues) const {
    // Cycle check does not need readings, so it always runs.
    if (cyclesSinceOverhaul_ >= cycleLimit_) {
        issues.push_back({Status::MaintenanceRequired, "overhaul overdue (cycle limit reached)"});
    } else if (cyclesSinceOverhaul_ >= ADVISORY_FRACTION * cycleLimit_) {
        issues.push_back({Status::Advisory, "overhaul due soon (90% of cycle limit used)"});
    }

    if (!hasReadings_) {
        issues.push_back({Status::Unknown, "no landing gear readings recorded"});  // SAF-01
        return;
    }
    if (brakeWear_ >= BRAKE_LIMIT) {
        issues.push_back({Status::MaintenanceRequired, "brake wear at or above 90%"});
    } else if (brakeWear_ >= BRAKE_ADVISORY) {
        issues.push_back({Status::Advisory, "brake wear at or above 75%"});
    }
    if (tyrePressure_ < TYRE_LOW_LIMIT || tyrePressure_ > TYRE_HIGH_LIMIT) {
        issues.push_back({Status::MaintenanceRequired, "tyre pressure outside 180-220 psi"});
    } else if (tyrePressure_ < TYRE_LOW_ADVISORY || tyrePressure_ > TYRE_HIGH_ADVISORY) {
        issues.push_back({Status::Advisory, "tyre pressure outside 190-210 psi"});
    }
}

void LandingGear::printDetails(std::ostream& out) const {
    Component::printDetails(out);
    out << "  Cycles since overhaul:   " << cyclesSinceOverhaul_ << " of " << cycleLimit_ << "\n";
    if (hasReadings_) {
        out << "  Brake wear:              " << brakeWear_ << " %\n"
            << "  Tyre pressure:           " << tyrePressure_ << " psi\n";
    } else {
        out << "  Readings:                none recorded\n";
    }
}
