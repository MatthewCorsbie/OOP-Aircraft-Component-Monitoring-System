#pragma once

#include "Component.h"

// An aircraft engine, monitored by exhaust gas temperature (EGT),
// oil pressure and vibration (FR-01).
class Engine : public Component {
public:
    // Warning and limit thresholds (FR-07)
    static constexpr double EGT_ADVISORY = 900.0;    // degrees C - advisory at or above
    static constexpr double EGT_LIMIT = 950.0;       // degrees C - maintenance at or above
    static constexpr double OIL_ADVISORY = 30.0;     // psi - advisory below
    static constexpr double OIL_LIMIT = 25.0;        // psi - maintenance below
    static constexpr double VIBRATION_ADVISORY = 1.0;  // ips - advisory at or above
    static constexpr double VIBRATION_LIMIT = 1.5;     // ips - maintenance at or above

    Engine(const std::string& id, const std::string& name, double maintenanceIntervalHours,
           double hoursSinceMaintenance);

    // Sets all three readings. Every value is checked first, so a bad value
    // changes nothing (FR-03, SAF-03).
    void updateReadings(double egt, double oilPressure, double vibration);

    bool hasReadings() const { return hasReadings_; }
    double getEgt() const { return egt_; }
    double getOilPressure() const { return oilPressure_; }
    double getVibration() const { return vibration_; }

    std::string getType() const override { return "Engine"; }
    void printDetails(std::ostream& out) const override;

protected:
    void checkTypeSpecificIssues(std::vector<Issue>& issues) const override;

private:
    bool hasReadings_ = false;
    double egt_ = 0.0;
    double oilPressure_ = 0.0;
    double vibration_ = 0.0;
};
