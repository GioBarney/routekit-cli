// Giovanni Noriega
// COSC 1337 - RouteKit
// PullSheet implementation

#include "PullSheet.h"
#include <algorithm>  // std::sort, std::find, std::min
#include <fstream>
#include <iomanip>    // std::setw, std::left, std::right
#include <map>

// ===========================================================================
// TOOLBOX FOR THIS FILE (concepts you may not have seen in class yet):
//
// 1. std::vector<T>  (dynamic array that resizes itself automatically)
//      v.push_back(x);   // append x to the end
//      v.empty();        // true if size is 0
//      v.size();         // number of elements
//      for (const auto& item : v) { ... }  // range-based loop (no copies!)
//
// 2. std::unique_ptr<Machine>  (smart pointer that auto-deletes when done)
//      Use -> just like a raw pointer:  m->getId(), m->getSlotCount(), m->getSlot(i)
//
// 3. std::map<Key, Value>  (like a dictionary: looks up a Value by its Key)
//      std::map<int, PullItem> table;
//      table[key]  // finds the entry for 'key', or auto-creates a default one if missing!
//      Looping over a map gives pairs:  for (auto& entry : table)
//          entry.first  = the key (int)
//          entry.second = the value (PullItem)
//
// 4. std::find(v.begin(), v.end(), value)  (from <algorithm>)
//      Searches a vector for 'value'. If it does NOT equal v.end(), it was found!
//
// 5. std::sort(v.begin(), v.end(), compareFn) + LAMBDA  (from <algorithm>)
//      A lambda is a mini unnamed function you write inline:
//          [](const Type& a, const Type& b) { return a.score > b.score; }
//      Return true if 'a' should come BEFORE 'b'.
// ===========================================================================

std::vector<PullItem> generatePullSheet(
    const Inventory& inventory,
    const std::vector<std::unique_ptr<Machine>>& machines,
    const std::vector<int>& routeMachineIds)
{
    std::vector<PullItem> result;

    // PSEUDOCODE - STEP 1: Total the need per product across all selected machines.
    //   - Create a map keyed by productId -> PullItem (so all slots across all
    //     machines that want the same product get combined into ONE entry).
    //   - Loop through every machine in 'machines':
    //       - If routeMachineIds is NOT empty, check if this machine's ID is in
    //         routeMachineIds (using std::find). If not on the route, skip it.
    //       - Loop through each slot of this machine (0 to slotCount - 1):
    //           - Get the slot's deficit. If 0, skip it.
    //           - Look up (or create) the PullItem for slot.productId in your map.
    //           - Set its productId, add the deficit to totalNeeded, and push
    //             this machine's ID into its machineIds vector.
    //
    std::map<int, PullItem> byProduct;
    
    for(const auto& m : machines)
    {
        for(int i = 0; i < m->getSlotCount(); i++)
        {
            const Slot& slot = m->getSlot(i);

            if(slot.deficit() == 0)
            {
                continue;
            }
            PullItem& item = byProduct[slot.productId];
            item.productId = slot.productId;
            item.totalNeeded += slot.deficit();
            item.machineIds.push_back(m->getId());
        }

        
    }
    
    // PSEUDOCODE - STEP 2: Compare each product's TOTAL need against warehouse stock ONCE.
    //   (Doing this once per product prevents double-counting shared warehouse stock!)
    //   - Loop through every entry in your map:
    //       - Look up the product in 'inventory' using findById(item.productId).
    //       - If nullptr (a slot points at a missing/deleted product):
    //           - Give it a visible fallback name like "UNKNOWN PRODUCT #" + id
    //           - Set shortage = totalNeeded (never silently hide bad data).
    //       - Else (product found):
    //           - Copy product's name into productName.
    //           - packable = the smaller of totalNeeded and product's current stock (std::min).
    //           - shortage = totalNeeded minus packable.
    //           - Break packable into whole cases (packable / unitsPerCase)
    //             and leftover singles (packable % unitsPerCase).
    //       - Append the finished PullItem to 'result'.
    //
    for (auto& entry : byProduct)
        {
            PullItem& item = entry.second;
            const Product* prod = inventory.findById(item.productId);
            if(prod == nullptr)
            {
                item.productName = "UNKNOWN PRODUCT #" + std::to_string(item.productId);
                item.shortage = item.totalNeeded;
            }
            else
            {
                item.productName = prod->getName();
                item.packable = std::min(item.totalNeeded, prod->getStock());
                item.shortage = item.totalNeeded - item.packable;
                int upc = prod->getUnitsPerCase();
                if(upc > 0)
                {
                    item.cases = item.packable / upc;
                    item.singles = item.packable % upc;
                }
                else
                {
                    item.singles = item.packable;
                }
                
            }
            result.push_back(item);
        }
    // PSEUDOCODE - STEP 3: Sort 'result' so urgent shortages appear at the top.
    //   - Use std::sort with a lambda comparator:
    //       - Higher shortage comes first.
    //       - If two items have the same shortage, sort alphabetically by productName.
    std::sort(result.begin(), result.end(),
        [](const PullItem& a, const PullItem& b)
        {
            if(a.shortage != b.shortage)
            {
                return a.shortage > b.shortage;
            }
            return a.productName < b.productName;
        });

    return result;
}

bool exportPullSheetToFile(const std::vector<PullItem>& items, const std::string& filePath)
{
    // TOOLBOX - Writing formatted tables to a file:
    //   std::ofstream out(filePath);   // opens file for writing; check  if (!out)
    //   std::setw(n)                   // pads the NEXT printed value to width n
    //   std::left / std::right         // aligns text left or numbers right
    //   out.good()                     // true only if every write succeeded
    //   TIP: use '\n' instead of std::endl inside loops (endl flushes disk every line).
    //
    // PSEUDOCODE:
    // 1. Open 'filePath' with an std::ofstream. If opening failed, return false.
    // 2. Write a title line and a column header row:
    //      PRODUCT | NEED | PACK | CASES | SINGLE | SHORT
    //    (Use std::left + std::setw for text, std::right + std::setw for numbers.)
    // 3. Loop through 'items' and write one aligned row per item.
    //    If an item has shortage > 0, add a clear flag like "  <-- SHORT" at the end.
    // 4. Return whether the output stream is still good (out.good()).
    (void)items; (void)filePath;
    return false;
}
