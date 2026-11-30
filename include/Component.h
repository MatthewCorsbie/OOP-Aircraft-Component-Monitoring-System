#pragma once

#include <ostream>
#include <string>
#include <vector>

#include "Status.h"

// Abstract base class for every aircraft component
//
// It holds the data and behaviour that ALL components share: an identifier,
// a name and the maintenance-interval counters. Its data is private and can
// only be changed through methods that validate it first
//
// Engine and LandingGear inherit from it and override the
// virtual methods to add their own checks and details 

class Component {
public:
    static constexpr double MAX_INTERVAL_HOURS = 50000.0;
    static constexpr double MAX_HOURS = 200000.0;
    static constexpr double MAX_HOURS_PER_ENTRY = 24.0;
    static constexpr double ADVISORY_FRACTION = 0.9; // advisory at 90% of the interval

    Component(const std::string& id, const std::string& name, double maintenanceIntervalHours,
                double hoursSinceMaintenance);
    
    virtual ~Component() = default;

    Component(const Component&) = delete;
    Component& operator=(const Component&) = delete;

    const std::string& getId() const {return id_; }
    const std::string& getName() const {return name_; }
    double getMaintenanceInterval() const {return maintenanceInterval_; }
    double getHoursSinceMaintenance() const {return hoursSinceMaintenance_; }

    void addOperatingHours(double hours);

    void recordMaintenance();

    std::vector<Issue> getIssues() const;

    Status getStatus() const;

    virtual std::string getType() const = 0;

    virtual void printDetails(std::ostream& out) const;

    protected:
        virtual void checkTypeSpecificIssues(std::vector<Issue>& issues) const = 0;
    
    private:
        std::string id_;
        std::string name_;
        double maintenanceInterval_;
        double hoursSinceMaintenance_;
};