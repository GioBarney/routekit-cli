# RouteKit CLI

A local C++17 terminal program for running a vending route: warehouse inventory, vending machine slot tracking, and truck pull-sheet generation in one place.

COSC-1337 Major Project 4 (AI-Assisted Build Project), South Texas College, Fall 2026.

## Who it's for

Built for me and my wife to use before we load the van for a route and right after we get back.

## Features

1. **Warehouse Inventory (`Product` + `Inventory`)** — stores products in a custom dynamic heap array that doubles capacity automatically (`resize()`), implements the full **Rule of Five** (destructor, copy/move constructors, copy/move assignment via copy-and-swap), auto-assigns unique product IDs, and validates `receiveStock` / `removeStock` so stock never goes negative.
2. **Vending Machine Hierarchy (`Slot`, `Machine`, `SnackMachine`, `DrinkMachine`)** — demonstrates inheritance and runtime polymorphism via virtual `typeName()` and `restockPriority()` overrides, tracks per-slot capacity/quantity/deficit, and validates all slot additions and updates in one place.
3. **Truck Pull-Sheet Generator (`PullSheet`)** — aggregates slot deficits across all machines by `productId` using `std::map`, compares combined demand against warehouse stock once (preventing double-counting), splits packable units into whole cases and singles, flags unknown product IDs safely, and sorts urgent shortages to the top with `std::sort`.

## Future Work

- **JSON Save/Load (`src/Storage.cpp`)** — persist inventory and machines to disk using `nlohmann/json`.
- **Local Web Dashboard (`src/server.cpp` + `web/index.html`)** — browser/phone UI backed by an embedded C++ HTTP server (`cpp-httplib`), designed in [docs/API.md](docs/API.md).
- **Per-Machine Service Log & CSV Imports** — repair history per machine, Nayax sales report import, and Sam's Club price tracking.

## How to build and run

**Compiler:** MinGW-w64 `g++` (C++17)

**PowerShell (from the `RouteKit-CLI` project root):**
```powershell
# Build and run the main program
g++ -std=c++17 -Wall -Wextra -Iinclude src/main.cpp src/Product.cpp src/Inventory.cpp src/Machine.cpp src/PullSheet.cpp src/Storage.cpp -o build/routekit.exe
.\build\routekit.exe

# Build and run tests
g++ -std=c++17 -Wall -Wextra -Iinclude tests/run_tests.cpp src/Product.cpp src/Inventory.cpp src/Machine.cpp src/PullSheet.cpp src/Storage.cpp -o build/run_tests.exe
.\build\run_tests.exe
```

**Git Bash / MSYS2:**
```bash
bash build.sh
./build/routekit.exe
```

## Screenshot

<!-- Save your terminal screenshot as docs/screenshot.png and it will appear below -->
![RouteKit CLI Running](docs/screenshot.png)

## Project docs

- [Proposal](docs/ProjectProposal.pdf)
- [AI Log](docs/AI_LOG.md)
- [Test Plan](docs/TEST_PLAN.md)
- [Checkpoints](docs/CHECKPOINTS.md)
- [Web API Design](docs/API.md)

## Folder layout

- `src/` — C++ source and header files (`Product`, `Inventory`, `Machine`, `PullSheet`, `Storage`, `main`)
- `include/` — third-party single-header libraries for future web/JSON work (`httplib.h`, `json.hpp`)
- `tests/` — unit test harness (`run_tests.cpp`)
- `docs/` — proposal, AI log, test plan, checkpoints, and API design
- `data/` — save files directory
