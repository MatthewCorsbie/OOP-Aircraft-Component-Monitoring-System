#pragma once

#include <string>

#include "DataProvider.h"

// Reads components from an XML file in this format (IF-02):
//
//   <components>
//     <engine id="ENG-001" name="No.1 Engine" interval="500" hoursSince="120"
//             egt="870" oilPressure="45" vibration="0.6"/>
//     <landingGear id="LDG-001" name="Nose Gear" interval="600" hoursSince="80"
//                  cycleLimit="20000" cycles="6400" brakeWear="40" tyrePressure="200"/>
//   </components>
//
// The reading attributes (egt..., brakeWear...) are optional; without them the
// component's status is Unknown.
class XmlDataProvider : public DataProvider {
public:
    explicit XmlDataProvider(const std::string& filename) : filename_(filename) {}

    std::vector<std::unique_ptr<Component>> loadComponents() override;

    // Does the actual work on XML text. Kept public so it can be tested
    // without creating files.
    static std::vector<std::unique_ptr<Component>> parseXml(const std::string& xmlText);

private:
    std::string filename_;
};
