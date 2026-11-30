# Design

## 1. Overview
The system is a command-line program built from **9 classes in 4 layers**. Each layer only uses the layers below it (diagram `02_package_component`).

| Layer | Classes | Job |
|---|---|---|
| User interface | `main`, `Menu` | Shows the menu, reads what the user types, prints results |
| Management | `ComponentManager` | Holds all components; adds, finds, replaces, reports |
| Data access | `DataProvider` (interface), `XmlDataProvider` | Loads components from a file |
| Domain | `Component` (abstract), `Engine`, `LandingGear`, `Status`/`Issue`, `Validation` | The components themselves and their rules |

## 2. Class responsibilities

| Class | Responsibility |
|---|---|
| `Component` | Abstract base class. Holds what every component has: ID, name, maintenance interval and hours since maintenance. Provides the shared behaviour (record hours, record maintenance, the maintenance-interval check) and works out the overall status. |
| `Engine` | Adds EGT, oil pressure and vibration readings and the engine checks. |
| `LandingGear` | Adds brake wear, tyre pressure, landing cycles and the landing-gear checks; records landings and overhauls. |
| `Status`, `Issue` | `Status` is the four health levels in order of severity. An `Issue` is one problem found, with its severity and a message. |
| `Validation` | Small helper functions that check ranges and turn text into numbers safely. |
| `ComponentManager` | Owns all components as `std::unique_ptr<Component>`. Stops duplicate IDs and more than 64 components. Prints the fleet report. |
| `DataProvider` | Interface: "something that can give me a list of components". |
| `XmlDataProvider` | Implements `DataProvider` by reading an XML file. |
| `Menu` | The text menu. Reads from an input stream and writes to an output stream, so the tests can drive it. |

## 3. How the four OOP principles are used

**Abstraction.** `Component` is an abstract class: it has pure virtual functions (`getType()`, `checkTypeSpecificIssues()`), so you cannot create a plain "Component", only an Engine or a LandingGear. `DataProvider` is an interface. `Menu` loads files through `DataProvider&`, so it does not depend on how the data is stored.

**Encapsulation.** All data members are `private`. They can only be changed through methods that check the new values first. For example, `Engine::updateReadings()` checks all three readings *before* storing any of them, so a bad value never leaves the engine half-updated (SAF-03). The constructors check their arguments too, so an invalid component can never exist.

**Inheritance.** `Engine` and `LandingGear` inherit from `Component`. They reuse its data and methods (ID, hours, maintenance check, `addOperatingHours`, `recordMaintenance`) and only add what is different about them.

**Polymorphism.** `ComponentManager` keeps one list of `std::unique_ptr<Component>`. When it calls `component->getStatus()` or `component->getType()`, C++ runs the Engine or LandingGear version depending on the real object (dynamic dispatch through virtual functions). `printDetails()` is overridden: each derived class calls the base version and then adds its own lines.

**Key design idea - shared check plus a type-specific hook** (activity diagram `07`):

```cpp
std::vector<Issue> Component::getIssues() const {
    std::vector<Issue> issues;
    if (hoursSinceMaintenance_ >= maintenanceInterval_)                      // shared rule
        issues.push_back({Status::MaintenanceRequired, "maintenance overdue"});
    else if (hoursSinceMaintenance_ >= ADVISORY_FRACTION * maintenanceInterval_)
        issues.push_back({Status::Advisory, "maintenance due soon (90% of interval used)"});
    checkTypeSpecificIssues(issues);                                         // virtual: Engine or LandingGear
    return issues;
}
```
The shared maintenance rule is written **once**, in the base class, and every derived class gets it automatically. A derived class only has to supply its own checks. (This is the *Template Method* design pattern.)

## 4. Design decisions

| Decision | Why | Trade-off |
|---|---|---|
| **Simplified design (version 2).** The first version had about 30 classes in 7 packages, custom error-code types, a visitor pattern and a hand-written general XML parser. It was rewritten as 9 classes. | The first version was hard to understand and explain, which is itself a maintainability problem. The simpler design meets the same needs with about 70 % less code. | Fewer formal safeguards (e.g. exceptions are used instead of error codes); see §6. |
| Exceptions (`std::invalid_argument`, `std::runtime_error`) for invalid data | Simple and standard C++. A constructor cannot return an error code, so it throws instead. | High-integrity standards often restrict exceptions. Here they are only used for input errors and are always caught by the menu. |
| `dynamic_cast` to reach Engine-only or LandingGear-only methods | Clear and easy to read. If it is the wrong type, the menu says so (FR-13). | Adding a new type means the menu needs new code. A visitor pattern avoids casts but is harder to follow. |
| Thresholds as `static constexpr` constants in each class | Easy to find and review; no "magic numbers" in the logic. | Changing them needs a recompile. |
| Status is calculated every time, never stored | It can never be out of date (SAF-04). | Slightly more work, but measured well under the 100 ms limit. |
| Loading is all-or-nothing (`replaceAll` builds a temporary list first) | A bad or cut-off file can never leave half the data loaded (SAF-06). | None worth noting. |
| `Menu` takes `istream&`/`ostream&` | The whole menu can be tested automatically with prepared text (NFR-04). | None. |

## 5. XML file format (IF-02)

```xml
<?xml version="1.0" encoding="UTF-8"?>
<components>
  <engine id="ENG-001" name="No.1 Engine" interval="500" hoursSince="120"
          egt="870" oilPressure="45" vibration="0.6"/>
  <landingGear id="LDG-001" name="Nose Gear" interval="600" hoursSince="80"
               cycleLimit="20000" cycles="6400" brakeWear="40" tyrePressure="200"/>
</components>
```
* Readings (`egt`/`oilPressure`/`vibration`, `brakeWear`/`tyrePressure`) are optional, but must all be given together. Without them, the status is Unknown.
* Comments and the `<?xml ?>` line are allowed. `<!DOCTYPE>`/`<!ENTITY>`, unknown elements and unknown attributes are rejected.
* The reader is deliberately simple: it does not support attribute values containing `>`, or the `&lt;` style escapes.

## 6. Limitations and possible improvements
1. **No saving.** Changes are lost when the program exits. Improvement: add an XML *writer*, i.e. a `save` method on `DataProvider`.
2. **Wrong-but-valid ID.** If the user types another real ID by mistake, the wrong component is updated. Improvement: ask "Update ENG-002 (No.2 Engine)? y/n".
3. **Adding a third component type** needs a new class (easy) plus changes in `Menu` and `XmlDataProvider` (the `dynamic_cast` and creation code).
4. **Simple XML reader.** It handles only this file format, not general XML. A library would be more complete but adds a dependency.
5. **Fixed 64-component limit** and thresholds compiled into the program.
6. **Parameter mix-ups.** Constructors take several `double` values in a row (interval, hours), which could be swapped by mistake. Improvement: small types such as `Hours`.
