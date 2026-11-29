// Tests for the behaviour that EVERY component shares (Component base class).
// Several tests run the same checks on both an Engine and a LandingGear
// through a Component reference - this checks that both derived classes
// behave correctly when used through the base class (polymorphism).

#include <cmath>
#include <memory>
#include <vector>

#include "Engine.h"
#include "LandingGear.h"
#include "TestFramework.h"

namespace {

std::unique_ptr<Component> makeEngine(double hoursSince) {
    auto engine = std::make_unique<Engine>("ENG-001", "Test Engine", 500.0, hoursSince);
    engine->updateReadings(850.0, 45.0, 0.5);  // healthy readings
    return engine;
}

std::unique_ptr<Component> makeGear(double hoursSince) {
    auto gear = std::make_unique<LandingGear>("LDG-001", "Test Gear", 500.0, hoursSince, 20000, 0);
    gear->updateReadings(40.0, 200.0);  // healthy readings
    return gear;
}

}  // namespace

TEST(TC_C01, "FR-04", "Normal", "Adding 2.5 operating hours increases hours since maintenance by 2.5") {
    auto engine = makeEngine(10.0);
    engine->addOperatingHours(2.5);
    CHECK_EQUAL(12.5, engine->getHoursSinceMaintenance());
}

TEST(TC_C02, "DAT-01", "Boundary", "Hours entry: 0.1 and 24 accepted; 0 and 24.1 rejected") {
    auto engine = makeEngine(0.0);
    CHECK_THROWS(engine->addOperatingHours(0.0));
    CHECK_THROWS(engine->addOperatingHours(24.1));
    engine->addOperatingHours(0.1);
    engine->addOperatingHours(24.0);
    CHECK_EQUAL(24.1, std::round(engine->getHoursSinceMaintenance() * 10.0) / 10.0);
}

TEST(TC_C03, "SAF-03", "Invalid", "Negative and NaN hours are rejected and the hours are unchanged") {
    auto engine = makeEngine(10.0);
    CHECK_THROWS(engine->addOperatingHours(-5.0));
    CHECK_THROWS(engine->addOperatingHours(std::nan("")));
    CHECK_EQUAL(10.0, engine->getHoursSinceMaintenance());
}

TEST(TC_C04, "FR-05", "Normal", "Recording maintenance sets hours since maintenance back to 0") {
    auto engine = makeEngine(480.0);
    engine->recordMaintenance();
    CHECK_EQUAL(0.0, engine->getHoursSinceMaintenance());
}

TEST(TC_C05, "FR-06,NFR-03", "Boundary",
     "Both types, interval 500 h: 449.9 Normal, 450 Advisory, 499.9 Advisory, 500 Maintenance Required") {
    // Same test for each derived class, used only through the base class.
    std::vector<std::unique_ptr<Component> (*)(double)> makers = {makeEngine, makeGear};
    for (auto make : makers) {
        CHECK_EQUAL(Status::Normal, make(449.9)->getStatus());
        CHECK_EQUAL(Status::Advisory, make(450.0)->getStatus());
        CHECK_EQUAL(Status::Advisory, make(499.9)->getStatus());
        CHECK_EQUAL(Status::MaintenanceRequired, make(500.0)->getStatus());
    }
}

TEST(TC_C06, "DAT-03", "Invalid", "Badly formed IDs are rejected (lower case, no hyphen, letter in number, empty)") {
    CHECK_THROWS(Engine("eng-001", "E", 500.0, 0.0));
    CHECK_THROWS(Engine("ENG001", "E", 500.0, 0.0));
    CHECK_THROWS(Engine("ENG-01A", "E", 500.0, 0.0));
    CHECK_THROWS(Engine("", "E", 500.0, 0.0));
}

TEST(TC_C07, "DAT-01", "Boundary", "Interval 1 and 50000 accepted, 0 and 50001 rejected; empty or 41-char name rejected") {
    CHECK_EQUAL(1.0, Engine("ENG-001", "E", 1.0, 0.0).getMaintenanceInterval());
    CHECK_EQUAL(50000.0, Engine("ENG-001", "E", 50000.0, 0.0).getMaintenanceInterval());
    CHECK_THROWS(Engine("ENG-001", "E", 0.0, 0.0));
    CHECK_THROWS(Engine("ENG-001", "E", 50001.0, 0.0));
    CHECK_THROWS(Engine("ENG-001", "", 500.0, 0.0));
    CHECK_THROWS(Engine("ENG-001", std::string(41, 'x'), 500.0, 0.0));
}

TEST(TC_C08, "FR-09,SAF-02", "Normal", "Severity order Normal < Advisory < Maintenance Required < Unknown; only Normal/Advisory serviceable") {
    CHECK_EQUAL(Status::Advisory, worstOf(Status::Normal, Status::Advisory));
    CHECK_EQUAL(Status::MaintenanceRequired, worstOf(Status::MaintenanceRequired, Status::Advisory));
    CHECK_EQUAL(Status::Unknown, worstOf(Status::MaintenanceRequired, Status::Unknown));
    CHECK_TRUE(isServiceable(Status::Advisory));
    CHECK_TRUE(!isServiceable(Status::Unknown));
}

TEST(TC_C09, "NFR-03", "Normal", "Engines and landing gears stored together as Component pointers report their own type") {
    std::vector<std::unique_ptr<Component>> components;
    components.push_back(makeEngine(0.0));
    components.push_back(makeGear(0.0));
    CHECK_EQUAL("Engine", components[0]->getType());
    CHECK_EQUAL("Landing Gear", components[1]->getType());
}

TEST(TC_C10, "SAF-01", "Normal", "A new engine and a new landing gear with no readings are Unknown, never Normal") {
    const Engine engine("ENG-001", "E", 500.0, 0.0);
    const LandingGear gear("LDG-001", "G", 500.0, 0.0, 20000, 0);
    CHECK_EQUAL(Status::Unknown, engine.getStatus());
    CHECK_EQUAL(Status::Unknown, gear.getStatus());
}

TEST(TC_C11, "DAT-01,SAF-03", "Boundary", "Hours that would take the total above 200000 are rejected and nothing changes") {
    Engine engine("ENG-001", "E", 50000.0, 199990.0);
    CHECK_THROWS(engine.addOperatingHours(20.0));
    CHECK_EQUAL(199990.0, engine.getHoursSinceMaintenance());
    engine.addOperatingHours(10.0);  // exactly 200000 is allowed
    CHECK_EQUAL(200000.0, engine.getHoursSinceMaintenance());
}
