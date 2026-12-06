// Giovanni Noriega
// COSC 1337 - RouteKit
// Storage header - save/load everything as JSON (nlohmann/json library)
//
// WHY JSON instead of my own text format:
//   Product names can contain spaces, commas, quotes ("Lay's"). A homemade
//   "name,stock,price" format breaks on those. JSON already handles escaping,
//   the browser speaks JSON natively, and the file is human-readable.

#ifndef STORAGE_H
#define STORAGE_H

#include <memory>
#include <string>
#include <vector>
#include "Inventory.h"
#include "Machine.h"

// Save products + machines to filePath (e.g. data/routekit.json).
// Returns true only if the whole file was written.
bool saveRouteData(
    const std::string& filePath,
    const Inventory& inventory,
    const std::vector<std::unique_ptr<Machine>>& machines
);

// Load products + machines from filePath.
// ALL-OR-NOTHING: loads into temporary objects first; the real inventory/machines
// are only replaced if the entire file is valid. A corrupt file can't wipe your data.
// On failure returns false and writes the reason into 'error' (for the UI to show).
bool loadRouteData(
    const std::string& filePath,
    Inventory& inventory,
    std::vector<std::unique_ptr<Machine>>& machines,
    std::string& error
);

#endif
