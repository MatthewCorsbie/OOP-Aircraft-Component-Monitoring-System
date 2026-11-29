#include "Status.h"

std::string toString(Status status) {
    switch(status){
        case Status::Normal:return "Normal";
        case Status::Advisory:return "Advisory";
        case Status::MaintenanceRequired: return "Maintenance Required";
        case Status::Unknown:return "Unknown";
    }
    return "Unknown"; 
}
    std::ostream& operator<<(std::ostream& out, Status status) {return out <<toString(status);}

    Status worstOf(Status a, Status b) {
        return(static_cast<int>(a) >= static_cast<int>(b)) ? a:b;

    }

    bool isServiceable(Status status) {return status == Status::Normal || status == Status::Advisory;}