# Requirements - Aircraft Component Monitoring System (ACMS)

**Scope:** a command-line prototype that keeps condition data about aircraft components (Engines and Landing Gear) and reports whether each one is operating normally or needs maintenance. It is **advisory only**: decisions about releasing an aircraft stay with certified engineers.

**How the requirements are written** (based on ISO/IEC/IEEE 29148): each requirement has a unique ID and one "shall" statement, and can be checked by a test (T), inspection (I) or analysis (A). Limits say whether the boundary value itself is included (≥, <, etc.), so the boundary tests are unambiguous. The thresholds are realistic example values for a prototype, not figures from any aircraft manual.

## 1. Stakeholder needs (from the assignment brief)

| ID | Need |
|---|---|
| SN-1 | Represent different component types that share common behaviour but also have their own behaviour |
| SN-2 | Keep information about each component's condition |
| SN-3 | Report whether each component is operating normally or needs maintenance |
| SN-4 | Let the user create and update component information |
| SN-5 | Handle inappropriate or unexpected input |
| SN-6 | Be written in C++ using classes, encapsulation, inheritance and polymorphism |
| SN-7 | Never mislead the user into thinking a component is fine when it may not be (safety) |

## 2. Functional requirements

| ID | Requirement | Need | Check |
|---|---|---|---|
| FR-01 | The system shall support an **Engine** component with readings for exhaust gas temperature (EGT, °C), oil pressure (psi) and vibration (ips). | SN-1 | T |
| FR-02 | The system shall support a **Landing Gear** component with readings for brake wear (%) and tyre pressure (psi), plus a count of landings (cycles) since overhaul and a cycle limit. | SN-1 | T |
| FR-03 | The user shall be able to update a component's readings; all readings of one component are updated together. | SN-4 | T |
| FR-04 | The user shall be able to record operating hours against any component, and landings against a landing gear. | SN-4 | T |
| FR-05 | The user shall be able to record maintenance (sets hours since maintenance to 0) and, for a landing gear, an overhaul (sets cycles to 0). | SN-4 | T |
| FR-06 | For every component: **Maintenance Required** when hours since maintenance ≥ the interval; otherwise **Advisory** when ≥ 90 % of the interval. | SN-3 | T |
| FR-07 | Type-specific checks shall use these thresholds: | SN-3 | T |
| | Engine EGT: Advisory ≥ 900, Maintenance Required ≥ 950 · Oil pressure: Advisory < 30, Maintenance Required < 25 · Vibration: Advisory ≥ 1.0, Maintenance Required ≥ 1.5 | | |
| | Landing gear brake wear: Advisory ≥ 75, Maintenance Required ≥ 90 · Tyre pressure: Advisory outside 190–210, Maintenance Required outside 180–220 · Cycles: Advisory ≥ 90 % of limit, Maintenance Required ≥ limit | | |
| FR-08 | The system shall list every issue found on a component, so the user can see **why** it has its status. | SN-3 | T |
| FR-09 | A component's status shall be the worst of its issues, or **Normal** if there are none, in the order Normal < Advisory < Maintenance Required < Unknown. | SN-3 | T |
| FR-10 | The system shall print a fleet status report showing, for every component, its ID, type, status, name and issues, plus how many components are in each status. | SN-3 | T |
| FR-11 | The user shall be able to add a new Engine or Landing Gear. | SN-4 | T |
| FR-12 | The user shall be able to view all details of one component (common and type-specific). | SN-2 | T |
| FR-13 | A type-specific operation (e.g. engine readings) on the wrong type of component shall be refused with a message. | SN-5 | T |
| FR-14 | An operation on a component ID that does not exist shall be refused with a message. | SN-5 | T |
| FR-15 | The system shall load components from an XML file, either named when the program starts or chosen from the menu. | SN-2, SN-4 | T |

## 3. Data requirements

| ID | Requirement | Need | Check |
|---|---|---|---|
| DAT-01 | Common values shall be in range: maintenance interval 1–50 000 h; hours since maintenance 0–200 000 h; one hours entry 0.1–24 h; name 1–40 characters. | SN-5 | T |
| DAT-02 | Readings shall be in range: EGT −60 to 1200 °C; oil 0–200 psi; vibration 0–10 ips; brake wear 0–100 %; tyre 0–400 psi; cycle limit 1–100 000; cycles 0–100 000; one landings entry 1–100. | SN-5 | T |
| DAT-03 | A component ID shall be three capital letters, a hyphen and three digits (e.g. `ENG-001`). | SN-5 | T |
| DAT-04 | Numbers typed or read from a file shall be accepted only if the **whole** text is a number using `.` as the decimal point (so `12abc` and `12,5` are rejected). | SN-5 | T |

## 4. Interface requirements

| ID | Requirement | Need | Check |
|---|---|---|---|
| IF-01 | The system shall use a numbered text menu on the command line (standard input/output). Windows line endings shall be accepted. | SN-4 | T |
| IF-02 | The XML file shall contain one `<components>` element with self-closing `<engine .../>` and `<landingGear .../>` elements (format in `design.md` §5). Unknown elements or attributes shall be rejected. | SN-2 | T |
| IF-03 | Every rejected input shall be explained (reason and, for numbers, the valid range). A badly typed number shall be asked for again. File errors shall give the line number. | SN-5 | T |
| IF-04 | The program shall accept an optional XML file name as its command-line argument. | SN-4 | D (demonstration) |

## 5. Safety requirements

These come from asking "how could this system mislead the user?" (see `safety_and_risk.md`).

| ID | Requirement | Need | Check |
|---|---|---|---|
| SAF-01 | A component with no readings shall be **Unknown**, never Normal. | SN-7 | T |
| SAF-02 | Unknown and Maintenance Required components shall be shown as **NOT SERVICEABLE**, and the report shall show the not-serviceable count first. | SN-7 | T |
| SAF-03 | Invalid values (including NaN) shall be rejected and the component left completely unchanged. | SN-5, SN-7 | T |
| SAF-04 | Status shall be calculated from the current data every time it is requested (never stored and left out of date). | SN-7 | T |
| SAF-05 | Two components with the same ID shall not be allowed. | SN-7 | T |
| SAF-06 | Loading a file shall be all-or-nothing: if anything in it is invalid (including a file that has been cut off), nothing is loaded and the current components are kept. | SN-7 | T |
| SAF-07 | The XML reader shall reject `<!DOCTYPE>`/`<!ENTITY>` declarations (blocks "billion laughs" style attacks). | SN-5 | T |
| SAF-08 | The program shall not crash on any input, including input ending unexpectedly. | SN-5 | T |

## 6. Performance requirements

| ID | Requirement | Need | Check |
|---|---|---|---|
| PERF-01 | A status report for 64 components shall be produced in under 100 ms. | SN-3 | T |
| PERF-02 | The system shall hold up to 64 components and refuse a 65th. | SN-2 | T |
| PERF-03 | XML files larger than 1 MB shall be rejected. | SN-5 | T |

## 7. Non-functional requirements

| ID | Requirement | Need | Check |
|---|---|---|---|
| NFR-01 | The system shall be written in standard C++17 with no third-party libraries. | SN-6 | I |
| NFR-02 | The code shall compile with zero warnings on GCC and Clang with strict warnings turned on. | SN-6 | A |
| NFR-03 | The design shall use an abstract base class, at least two derived component classes, polymorphism through base-class pointers, and private data (encapsulation). | SN-6 | T, I |
| NFR-04 | The menu shall be testable without a keyboard (input and output streams are passed in). | SN-6 | I |
| NFR-05 | The tests shall run with no memory errors reported by AddressSanitizer/UBSan or Valgrind. | SN-6 | A |
