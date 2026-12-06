// Giovanni Noriega
// COSC 1337 - RouteKit
// PullSheet header - the truck packing list
//
// THE PROBLEM IT SOLVES (this is the "smart" part of your project - demo it!):
//   Machine A needs 8 Doritos, machine B needs 8 Doritos, the warehouse has 10.
//   A naive app checks each machine alone: "8 <= 10, OK!" twice -> tells you to
//   pack 16 bags you don't have. We ADD UP the need per product across the whole
//   route FIRST, then compare against stock ONCE: need 16, pack 10, short 6.

#ifndef PULLSHEET_H
#define PULLSHEET_H

#include <memory>
#include <string>
#include <vector>
#include "Inventory.h"
#include "Machine.h"

// One line on the pull-sheet
struct PullItem
{
    int productId = 0;
    std::string productName;
    int totalNeeded = 0;  // units needed across all machines on today's route
    int packable = 0;     // units we can actually pack = min(totalNeeded, stock)
    int shortage = 0;     // totalNeeded - packable  (0 = we have enough)
    int cases = 0;        // packable / unitsPerCase  -> grab this many full cases
    int singles = 0;      // packable % unitsPerCase  -> plus this many loose units
    std::vector<int> machineIds;  // which machines need this product (for loading order)
};

// Build the pull-sheet.
//  - READ-ONLY: takes 'const Inventory&', so the compiler itself guarantees that
//    previewing a pull-sheet can NEVER change stock. (You can't call
//    removeStock on a const object - try it, it won't compile.)
//  - routeMachineIds: which machines you're visiting today. Empty = all machines.
//  - Sorted: biggest shortage first, then by name -> problems are at the top.
std::vector<PullItem> generatePullSheet(
    const Inventory& inventory,
    const std::vector<std::unique_ptr<Machine>>& machines,
    const std::vector<int>& routeMachineIds = {}
);

// Write the pull-sheet as a neat printable table (e.g. data/pull_sheet.txt).
// Returns false if the file couldn't be written.
bool exportPullSheetToFile(const std::vector<PullItem>& items, const std::string& filePath);

#endif
