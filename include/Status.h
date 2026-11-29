#pragma once

#include <ostream>
#include <string>

//Health status of a component in order from best to worst
//Unknown treated as worst status. If we do not have readings,
//we cannot say the component is healthy (SAF-01)

enum class Status { Normal, Advisory, MaintenanceRequired, Unknown };

std::string toString(Status status);
std::ostream& operator<<(std::ostream& out, Status status);

//Returns the more severe of two statusesFR-10
Status worstOf(Status a, Status b);

//A component is only serviceable if it is Normal or Advisory SAF-02
bool isServiceable(Status status);

struct Issue {
    Status severity;
    std::string message;
};