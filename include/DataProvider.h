#pragma once

#include <memory>
#include <vector>

#include "Component.h"

// Interface (abstract class) for anything that can supply components.
//
// The rest of the program only depends on this interface, so the data source
// can be swapped (XML file today; a database or a test stub tomorrow)
// without changing any other code (ABSTRACTION + POLYMORPHISM).
class DataProvider {
public:
    virtual ~DataProvider() = default;

    // Returns all the components from the source.
    // Throws std::runtime_error if the source cannot be read or is invalid.
    virtual std::vector<std::unique_ptr<Component>> loadComponents() = 0;
};
