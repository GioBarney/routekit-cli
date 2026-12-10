// Giovanni Noriega
// COSC 1337 - RouteKit
// PullSheet implementation

#include "PullSheet.h"
#include <algorithm>  // std::sort, std::find, std::min
#include <fstream>
#include <iomanip>    // std::setw, std::left, std::right
#include <map>
/*
    If routeCount > 0, loop from 0 to routeCount and check whether any routeIds[r] equals m->getId().
    If none match, continue.
*/
std::vector<PullItem> generatePullSheet(
    const Inventory& inventory,
    const std::vector<std::unique_ptr<Machine>>& machines,
    const int* routeIds, int routeCount
)
{
    std::vector<PullItem> result;

    // Step 1: Combine deficits per product across all machines using a map
    std::map<int, PullItem> byProduct;

    for(const auto& m : machines)
    {
        
        // Check if this machine is in the route
        if(routeCount > 0)
        {
            bool inRoute = false;
            for(int i = 0; i < routeCount; i++)
            {
                if(m->getId() == routeIds[i])
                {
                    inRoute = true;
                    break;
                }
            }
            if(!inRoute)
            {
                continue;
            }
        }
        
        for(int i = 0; i < m->getSlotCount(); i++)
        {
            const Slot& slot = m->getSlot(i);

            if(slot.deficit() == 0) // skip full slots
            {
                continue;
            }
            PullItem& item = byProduct[slot.productId];
            item.productId = slot.productId;
            item.totalNeeded += slot.deficit();
            item.machineIds.push_back(m->getId());
        }
    }
    
    // Step 2: Check warehouse stock once per product and split into cases + singles
    for (auto& entry : byProduct)
    {
        PullItem& item = entry.second;
        const Product* prod = inventory.findById(item.productId);
        if(prod == nullptr)
        {
            // Missing product: show fallback name and mark full amount as shortage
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
                item.cases = item.packable / upc;   // whole cases
                item.singles = item.packable % upc; // leftover singles
            }
            else
            {
                item.singles = item.packable;
            }
        }
        result.push_back(item);
    }

    // Step 3: Sort so highest shortages appear first, then alphabetically by name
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
    // Future work: export formatted pull-sheet table to a text file
    (void)items; (void)filePath;
    return false;
}
