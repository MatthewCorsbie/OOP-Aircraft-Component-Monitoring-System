#include "ComponentManager.h"

#include <iomanip>
#include <stdexcept>
#include <utility>

void ComponentManager::addComponent(std::unique_ptr<Component> component) {
    if (!component) {
        throw std::invalid_argument("cannot add an empty component");
    }
    if (findComponent(component->getId()) != nullptr) {
        throw std::invalid_argument("a component with ID " + component->getId() + " already exists");
    }
    if (components_.size() >= MAX_COMPONENTS) {
        throw std::invalid_argument("cannot add more than 64 components");
    }
    components_.push_back(std::move(component));
}

Component* ComponentManager::findComponent(const std::string& id) const {
    for (const auto& component : components_) {
        if (component->getId() == id) {
            return component.get();
        }
    }
    return nullptr;
}

void ComponentManager::replaceAll(std::vector<std::unique_ptr<Component>> newComponents) {
    // Build the new list in a temporary manager first. If addComponent throws
    // part-way through, this object has not been touched (all-or-nothing).
    ComponentManager temporary;
    for (auto& component : newComponents) {
        temporary.addComponent(std::move(component));
    }
    components_ = std::move(temporary.components_);
}

int ComponentManager::countWithStatus(Status status) const {
    int total = 0;
    for (const auto& component : components_) {
        if (component->getStatus() == status) {
            ++total;
        }
    }
    return total;
}

int ComponentManager::countNotServiceable() const {
    return countWithStatus(Status::MaintenanceRequired) + countWithStatus(Status::Unknown);
}

void ComponentManager::printStatusReport(std::ostream& out) const {
    out << "================ FLEET STATUS REPORT ================\n";
    if (components_.empty()) {
        out << "No components loaded.\n";
        return;
    }
    // Most important information first (SAF-02).
    out << "NOT SERVICEABLE: " << countNotServiceable() << " of " << components_.size() << " components\n"
        << "Normal: " << countWithStatus(Status::Normal) << "   Advisory: " << countWithStatus(Status::Advisory)
        << "   Maintenance Required: " << countWithStatus(Status::MaintenanceRequired)
        << "   Unknown: " << countWithStatus(Status::Unknown) << "\n"
        << "-----------------------------------------------------\n";
    for (const auto& component : components_) {
        // getType() and getStatus() are resolved at run time for each real type.
        const Status status = component->getStatus();
        out << std::left << std::setw(9) << component->getId() << std::setw(14) << component->getType()
            << std::setw(22) << toString(status) << component->getName()
            << (isServiceable(status) ? "" : "  [NOT SERVICEABLE]") << "\n";
        for (const Issue& issue : component->getIssues()) {
            out << "           - " << issue.message << "\n";
        }
    }
    out << "=====================================================\n";
}
