# How the Standards Were Applied

This is a student prototype, so it does **not** comply fully with any of these standards. They were used as guidance, to follow good high-integrity practice where it was sensible for a project this size. Each section says what was done and what was not (the gaps).

Key: ● applied · ◐ partly applied · ○ not applied

## DO-178C - Software in airborne systems
The ACMS is ground-based and advisory, so DO-178C does not formally apply. Its main ideas were followed as good practice:

| DO-178C idea | Here | |
|---|---|---|
| Requirements written first and verifiable | `requirements.md`: 39 requirements, each with a check method | ● |
| Traceability: requirements ↔ code ↔ tests | `traceability.md`, checked automatically | ● |
| Requirements-based testing, including invalid and boundary input | 74 tests (26 normal, 14 boundary, 28 invalid, 6 robustness) | ● |
| Structural coverage analysis | 98.7 % of lines; the gaps found led to new tests, and the remaining lines are explained (`test_plan.md` §5) | ● |
| Problem reporting | `defect_log.md` | ● |
| Coding standard; zero warnings | Strict warnings treated as errors on GCC and Clang | ◐ no formal coding standard such as MISRA |
| Independent review and quality assurance | Not possible in a one-person project | ○ |
| Plans (PSAC, SDP, SVP...) | Not written - only this summary | ○ |

## DO-332 - Object-oriented supplement to DO-178C
| OO concern | Here | |
|---|---|---|
| Subclasses must behave correctly when used through the base class (Liskov substitution) | TC-C05 runs the same test on Engine and LandingGear through `Component` | ● |
| Shallow, simple inheritance | One level only (Component → Engine / LandingGear) | ● |
| Safe deletion and no slicing | Virtual destructor; copying disabled in `Component` | ● |
| Dynamic memory | `std::unique_ptr` only (no raw `new`/`delete`); Valgrind 0 leaks | ● |
| Exceptions | **Used**, for invalid input; always caught by the menu. High-integrity projects often ban them - a known trade-off for simplicity | ◐ |
| Type conversion | `dynamic_cast` is used in the menu, and its result is always checked | ◐ |

## ISO/IEC/IEEE 29148 - Requirements
● Unique IDs, one "shall" each, measurable limits with clear boundaries (≥ / <), a need and a check method for each. ○ No priority attribute; requirements not reviewed with real users.

## ISO/IEC/IEEE 12207 (software) and 15288 (system) - Life-cycle processes
● Needs → requirements → design → build → test → verification were each done and recorded. The build was incremental, with a simplification (redesign) decision part-way through.
◐ Configuration management is basic (versioned files, no formal baselines).
○ Validation with real users, maintenance and disposal are out of scope.

## ISO/IEC/IEEE 16085 - Risk management
● Risk register with likelihood × impact, actions and remaining risk (`safety_and_risk.md` §4).
◐ Only one review of the risks (a short project).

## ISO/IEC/IEEE 42010 - Architecture description
● Stakeholders and their concerns (`requirements.md` §1), several views (use case, package, class, sequence, state, activity, deployment), design decisions with reasons (`design.md` §4).
◐ No formal "viewpoint" definitions.

## ISO/IEC 25010 - Product quality
| Quality | Evidence |
|---|---|
| Functional suitability | All 39 requirements traced and tested |
| Performance efficiency | 64-component report well under 100 ms (TC-M09) |
| Reliability | No crashes on bad input or cut-off files; sanitizers and Valgrind clean |
| Security | DOCTYPE/ENTITY attacks rejected (TC-X07) |
| Maintainability | 9 small classes, layered, low coupling (dependency diagram) |
| Safety | Unknown / NOT SERVICEABLE fail-safe default; fault tree |
| Usability | Every rejection explains why |

## Standards also worth mentioning in the report
* **ISO/IEC/IEEE 29119** (software testing): the test techniques used (equivalence partitioning, boundary value analysis) are defined in Part 4.
* **SAE ARP4761A / ARP4754B**: where hazard assessment and fault trees come from in aerospace.
* **MISRA C++:2023**: the usual C++ coding standard in aerospace; not formally applied here.
* **IEEE 1028** (software reviews): relevant to the review techniques the brief asks about.
