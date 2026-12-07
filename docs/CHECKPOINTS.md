# Checkpoints - RouteKit CLI

Due dates: copy them from Blackboard. Do not guess.

## Deliverables

| Item | Due | Status |
|------|-----|--------|
| Proposal | | Submitted, approved ("awesome project") |
| Public GitHub repo + README with screenshot | 2026-12-06 | Repo live (`GioBarney/routekit-cli`), README updated, screenshot pending |
| Working program, 3+ features | 2026-12-06 | Core classes complete & compiling (`Product`, `Inventory`, `Machine`, `PullSheet`); finishing `main.cpp` demo output |
| Tests or written test plan | 2026-12-06 | Test plan written (`docs/TEST_PLAN.md`); `tests/run_tests.cpp` compiles |
| AI Log (10+ entries, 3+ AI wrong) | 2026-12-06 | 14 / 10 entries, 3 / 3 AI-wrong (fill in remaining "What I learned" lines) |
| Demo video (3-5 min) | | Check Blackboard requirements |
| Live presentation | | Check Blackboard requirements |

## Build order

- [x] Menu skeleton that compiles and loops until quit
- [x] Product class + Inventory dynamic array (`addProduct`, `findById`, `receiveStock`, `removeStock`)
- [x] Array resize when full + full Rule of Five (copy/move constructors & assignment)
- [x] Machine hierarchy (`Slot`, `Machine`, `SnackMachine`, `DrinkMachine`) with polymorphism
- [x] Pull-sheet: aggregate missing slots across machines vs warehouse stock, sorted by shortage
- [x] Input/domain validation across `Product`, `Inventory`, and `Machine`
- [ ] `main.cpp` demo printing Inventory, Machines, and Pull-Sheet cleanly
- [ ] Test plan executed and actual results recorded
- [ ] README screenshot captured and committed
- [ ] Presentation practice: explain every line out loud
- [ ] Future work: Save/load JSON (`Storage.cpp`), local web dashboard (`server.cpp`), service log, CSV imports
