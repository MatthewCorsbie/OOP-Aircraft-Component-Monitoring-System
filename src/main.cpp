// Aircraft Component Monitoring System - command-line prototype.
//
// Usage:  acms [components.xml]
// If a file name is given, the components are loaded from it at start-up.

#include <exception>
#include <iostream>

#include "ComponentManager.h"
#include "Menu.h"
#include "XmlDataProvider.h"

int main(int argc, char* argv[]) {
    ComponentManager manager;

    if (argc > 1) {
        try {
            XmlDataProvider provider(argv[1]);
            manager.replaceAll(provider.loadComponents());
            std::cout << "Loaded " << manager.count() << " components from " << argv[1] << ".\n";
        } catch (const std::exception& error) {
            std::cout << "Could not load " << argv[1] << ": " << error.what() << "\nStarting with no components.\n";
        }
    }

    Menu menu(manager, std::cin, std::cout);
    menu.run();
    return 0;
}
