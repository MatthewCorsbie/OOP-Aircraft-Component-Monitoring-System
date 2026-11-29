#include "Component.h"

#include <cctype>
#include <stdexcept>

#include "Validation.h"

namespace {

// An identifier must look like ENG-001: three capital letters, a hyphen, three digits (DAT-03).
bool isValidId(const std::string& id) {
    if (id.size() != 7 || id[3] != '-') {
        return false;
    }
    for (std::size_t i = 0; i < 3; ++i) {
        if (!std::isupper(static_cast<unsigned char>(id[i])) ||
            !std::isdigit(static_cast<unsigned char>(id[i + 4]))) {
            return false;
        }
    }
    return true;
}

}  

Component::Component(const std::string& id, const std::string& name, double maintenanceIntervalHours,
                     double hoursSinceMaintenance)
    : id_(id), name_(name), maintenanceInterval_(maintenanceIntervalHours), hoursSinceMaintenance_(hoursSinceMaintenance) {
    if (!isValidId(id)) {
        throw std::invalid_argument("ID '" + id + "' must look like ENG-001 (3 capital letters, '-', 3 digits)");
    }
    if (name.empty() || name.size() > 40) {
        throw std::invalid_argument("name must be 1 to 40 characters");
    }
    requireInRange(maintenanceIntervalHours, 1.0, MAX_INTERVAL_HOURS, "maintenance interval");
    requireInRange(hoursSinceMaintenance, 0.0, MAX_HOURS, "hours since maintenance");
}

void Component::addOperatingHours(double hours) {
    requireInRange(hours, 0.1, MAX_HOURS_PER_ENTRY, "operating hours");
    if (hoursSinceMaintenance_ + hours > MAX_HOURS) {
        throw std::invalid_argument("hours since maintenance would exceed the maximum");
    }
    hoursSinceMaintenance_ += hours;
}

void Component::recordMaintenance() { hoursSinceMaintenance_ = 0.0; }

std::vector<Issue> Component::getIssues() const {
    std::vector<Issue> issues;

    // Check that applies to every component type (FR-06).
    if (hoursSinceMaintenance_ >= maintenanceInterval_) {
        issues.push_back({Status::MaintenanceRequired, "maintenance overdue"});
    } else if (hoursSinceMaintenance_ >= ADVISORY_FRACTION * maintenanceInterval_) {
        issues.push_back({Status::Advisory, "maintenance due soon (90% of interval used)"});
    }

    checkTypeSpecificIssues(issues);
    return issues;
}

Status Component::getStatus() const {
    Status status = Status::Normal;
    for (const Issue& issue : getIssues()) {
        status = worstOf(status, issue.severity);
    }
    return status;
}

void Component::printDetails(std::ostream& out) const {
    out << "  ID:                      " << id_ << "\n"
        << "  Name:                    " << name_ << "\n"
        << "  Type:                    " << getType() << "\n"
        << "  Maintenance interval:    " << maintenanceInterval_ << " h\n"
        << "  Hours since maintenance: " << hoursSinceMaintenance_ << " h\n";
}
