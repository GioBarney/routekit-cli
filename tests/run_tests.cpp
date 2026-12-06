// Giovanni Noriega
// COSC 1337 - RouteKit
// Automated tests - run with:  bash build.sh test
//
// WHY AUTOMATED TESTS: after every change you re-run ALL of them in 2 seconds.
// If something you finished yesterday breaks today, you find out immediately
// instead of in front of your professor. Put the PASS/FAIL output in TEST_PLAN.md.

#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include "../src/Product.h"
#include "../src/Inventory.h"
#include "../src/Machine.h"
#include "../src/PullSheet.h"

static int passed = 0;
static int failed = 0;

// Prints PASS/FAIL and keeps score.
void check(bool condition, const std::string& testName)
{
    std::cout << (condition ? "[PASS] " : "[FAIL] ") << testName << '\n';
    (condition ? passed : failed)++;
}

void testProduct()
{
    // TODO:
    // - 25 units, 12 per case -> getCases() == 2 and getSingles() == 1
    // - setStock(-5) returns false AND stock is unchanged
    // - unitsPerCase 0 is rejected (otherwise getCases() divides by zero!)
}

void testInventory()
{
    // TODO:
    // - Inventory inv(2); add 5 products -> getCount() == 5, getCapacity() >= 5
    //   (proves resize works)
    // - IDs handed out are 1,2,3,4,5 (addProduct return values)
    // - DEEP COPY: Inventory copy = inv; copy.receiveStock(1, 100);
    //     -> inv's product 1 stock did NOT change (if it did, copy is shallow = bug)
    // - MOVE: Inventory moved = std::move(copy); -> moved.getCount() == 5,
    //     copy.getCount() == 0
    // - removeStock(1, 999999) returns false; findById(42) == nullptr
}

void testMachines()
{
    // TODO:
    // - vector<unique_ptr<Machine>> v; push a SnackMachine and a DrinkMachine
    //   (std::make_unique<SnackMachine>(1, "Hospital"))
    // - Give both one slot: capacity 10, qty 2 (deficit 8)
    // - v[0]->typeName() == "Snack", v[1]->typeName() == "Drink"   <- polymorphism
    // - v[1]->restockPriority() > v[0]->restockPriority()
    // - addSlot with qty > capacity returns false; duplicate slot code returns false
}

void testPullSheet()
{
    // TODO - THE most important test (shared stock, no double counting):
    // - Inventory with 10 units of product #1
    // - Two machines, each with a slot needing 8 units of product #1
    // - generatePullSheet -> one row: totalNeeded 16, packable 10, shortage 6
    // - Stock of product #1 is STILL 10 afterwards (preview is read-only)
    // - With routeMachineIds = {first machine's id} -> totalNeeded 8, shortage 0
}

int main()
{
    std::cout << "=== RouteKit Tests ===\n";
    testProduct();
    testInventory();
    testMachines();
    testPullSheet();
    std::cout << "======================\n"
              << "Passed: " << passed << " | Failed: " << failed << '\n';
    return (failed == 0) ? 0 : 1;   // non-zero exit code = "something failed"
}
