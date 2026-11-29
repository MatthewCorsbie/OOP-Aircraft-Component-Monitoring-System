#pragma once

#include "Component.h"

// A landing gear assembly, monitored by brake wear, tyre pressure and the
// number of landings (cycles) since its last overhaul (FR-02).
class LandingGear : public Component {
public:
    // Warning and limit thresholds (FR-07)
    static constexpr double BRAKE_ADVISORY = 75.0;  // % worn - advisory at or above
    static constexpr double BRAKE_LIMIT = 90.0;     // % worn - maintenance at or above
    static constexpr double TYRE_LOW_LIMIT = 180.0;     // psi - maintenance below
    static constexpr double TYRE_LOW_ADVISORY = 190.0;  // psi - advisory below
    static constexpr double TYRE_HIGH_ADVISORY = 210.0; // psi - advisory above
    static constexpr double TYRE_HIGH_LIMIT = 220.0;    // psi - maintenance above
    static constexpr int MAX_CYCLES = 100000;
    static constexpr int MAX_LANDINGS_PER_ENTRY = 100;

    LandingGear(const std::string& id, const std::string& name, double maintenanceIntervalHours,
                double hoursSinceMaintenance, int cycleLimit, int cyclesSinceOverhaul);

    // Sets both readings; nothing changes if either value is invalid (FR-03, SAF-03).
    void updateReadings(double brakeWear, double tyrePressure);

    // Adds 1 to 100 landings (FR-04).
    void recordLandings(int landings);

    // Overhaul done: cycles go back to zero (FR-05).
    void recordOverhaul();

    bool hasReadings() const { return hasReadings_; }
    double getBrakeWear() const { return brakeWear_; }
    double getTyrePressure() const { return tyrePressure_; }
    int getCycleLimit() const { return cycleLimit_; }
    int getCyclesSinceOverhaul() const { return cyclesSinceOverhaul_; }

    std::string getType() const override { return "Landing Gear"; }
    void printDetails(std::ostream& out) const override;

protected:
    void checkTypeSpecificIssues(std::vector<Issue>& issues) const override;

private:
    int cycleLimit_;
    int cyclesSinceOverhaul_;
    bool hasReadings_ = false;
    double brakeWear_ = 0.0;
    double tyrePressure_ = 0.0;
};
