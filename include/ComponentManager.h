#pragma once

#include <memory>
#include <ostream>
#include <string>
#include <vector>

#include "Component.h"

// Owns and manages all the components in the system.
//
// It stores them as pointers to the BASE class (std::unique_ptr<Component>),
// so it can hold Engines and LandingGears in one list and treat them the
// same way (POLYMORPHISM). It never needs to know the concrete types.
class ComponentManager {
public:
    static constexpr std::size_t MAX_COMPONENTS = 64;  // PERF-02

    // Throws std::invalid_argument for a null component, a duplicate ID or a full list (FR-11, SAF-05).
    void addComponent(std::unique_ptr<Component> component);

    // Returns nullptr if there is no component with this ID (FR-14).
    Component* findComponent(const std::string& id) const;

    // Replaces ALL components in one step. If any of the new ones is invalid
    // (e.g. duplicate ID), it throws and the current list is kept (SAF-06).
    void replaceAll(std::vector<std::unique_ptr<Component>> newComponents);

    std::size_t count() const { return components_.size(); }
    int countWithStatus(Status status) const;
    int countNotServiceable() const;

    // Prints a summary followed by every component and its issues (FR-10).
    void printStatusReport(std::ostream& out) const;

private:
    std::vector<std::unique_ptr<Component>> components_;
};
