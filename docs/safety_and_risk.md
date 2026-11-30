# Safety and Risk

The ACMS is advisory only, but if it were trusted in real life its worst failure would be **telling an engineer a component is fine when it is not**. This document identifies how that could happen and what prevents it. The approach is a simplified version of the aerospace safety process (SAE ARP4761A: hazard assessment → fault tree → safety requirements).

## 1. Hazards

| ID | What could go wrong | Effect | Severity | Prevented by |
|---|---|---|---|---|
| H-1 | A component that needs maintenance is shown as Normal/Advisory | Aircraft could fly with a worn or faulty part | **High** | SAF-01..06, FR-06/07 |
| H-2 | The program crashes or cannot show status | Delay - engineers fall back to paper records | Medium | SAF-08 |
| H-3 | A healthy component is shown as needing maintenance | Unnecessary work (cost only) | Low | Exact limits, boundary tests |
| H-4 | An update is applied to the wrong component | Leads to H-1 for the real component | High | SAF-05; the ID is echoed back after every change |
| H-5 | Only part of a data file is loaded | Missing components look as if they don't exist | High | SAF-06 (DEF-02 found and fixed here) |

**Main safety principle: if in doubt, say it is NOT serviceable.** This is why missing readings give **Unknown**, and Unknown counts as worse than Maintenance Required.

## 2. Fault tree (diagram `10_fault_tree`)
The top event "component needing maintenance shown as OK" can be caused by any one of six things, joined by an OR gate. So **each one on its own** must be prevented:

| Cause | Prevention | Tests |
|---|---|---|
| Wrong limit or comparison (`>` vs `>=`) | Exact limits in FR-06/07; shared rule written once | TC-C05, TC-E02..04, TC-G02..05 |
| Bad value accepted (NaN, out of range, "12,5") | SAF-03, DAT-01/02/04 | TC-C03, TC-E06/07, TC-X05 |
| Missing readings treated as OK | SAF-01 → Unknown | TC-C10, TC-X02 |
| Old status shown | SAF-04 - recalculated every time | TC-E08 |
| Part of a file loaded | SAF-06 - all-or-nothing | TC-X12, TC-X13, TC-X15, TC-S08 |
| Update made to the wrong component | SAF-05 unique IDs; ID echoed | TC-M02. **Residual risk:** typing another valid ID cannot be detected - needs a confirmation prompt (improvement) |

## 3. Fault handling (diagram `11_fault_handling`)
* **Bad typed value** → asked again.
* **Invalid value** → exception thrown *before* anything changes; the menu prints the reason and "No changes were made".
* **Wrong ID or type** → message; nothing changes.
* **Bad file** → error with line number; the existing components are kept.
* **Input ends** → the program exits cleanly.

## 4. Project risk register (approach based on ISO/IEC/IEEE 16085)
Likelihood (L) and impact (I) are scored 1–5; exposure = L × I.

| ID | Risk | L | I | L×I | Action | After |
|---|---|---|---|---|---|---|
| R1 | Design too complex to explain in the report or viva | 4 | 4 | 16 | **Simplified the design** (version 2) | 2×4 = 8 |
| R2 | Threshold logic wrong at a boundary | 3 | 5 | 15 | Boundary tests at every limit | 1×5 = 5 |
| R3 | XML reader mishandles real files | 3 | 4 | 12 | Robustness tests on cut-off files (found DEF-01/02) | 1×4 = 4 |
| R4 | Memory errors not visible in normal testing | 2 | 4 | 8 | Sanitizers + Valgrind: 0 errors | 1×4 = 4 |
| R5 | Running out of time before the deadline | 4 | 5 | 20 | Automate tests and evidence; small increments | 2×5 = 10 |
| R6 | User updates the wrong component | 3 | 4 | 12 | ID echoed; confirmation prompt proposed | 2×4 = 8 (accepted) |
