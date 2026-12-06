// Giovanni Noriega
// COSC 1337 - RouteKit
// Storage implementation (JSON save/load)

#include "Storage.h"
#include <cstdio>     // std::remove, std::rename
#include <fstream>
// TODO: after downloading include/json.hpp, uncomment these two lines:
// #include "json.hpp"
// using json = nlohmann::json;

// ===========================================================================
// TOOLBOX - nlohmann::json (how to use the JSON library):
//   Creating JSON:
//     json obj;
//     obj["key"] = 42;                       // set a field (int, double, string, bool)
//     json arr = json::array();              // start an empty JSON list
//     arr.push_back({ {"a", 1}, {"b", "hi"} });  // add an object to a list
//     obj.dump(2);                           // turn into pretty-printed string (2-space indent)
//
//   Reading JSON:
//     json root = json::parse(inStream);     // parse from an std::ifstream (throws on bad JSON)
//     root.at("key").get<int>();            // read a field safely (.at() throws if missing!)
//     for (const auto& item : root.at("list")) { ... }
//   WHY .at() instead of []:  [] quietly returns null on a missing key; .at() throws
//   so our catch block catches corrupt/incomplete files instead of loading zeros.
//
//   Creating unique_ptr for subclasses:
//     std::unique_ptr<Machine> m = std::make_unique<SnackMachine>(id, loc);
//     vec.push_back(std::move(m));   // unique_ptr can't be copied, only moved!
// ===========================================================================

bool saveRouteData(
    const std::string& filePath,
    const Inventory& inventory,
    const std::vector<std::unique_ptr<Machine>>& machines)
{
    // PSEUDOCODE:
    // 1. Create a root JSON object and set a "version" field to 1
    //    (so future versions of your program can recognize old save formats).
    // 2. Build a "products" JSON array:
    //    - Loop over every product in 'inventory' (0 to getCount() - 1).
    //    - Push a JSON object with all 8 fields: id, name, category, stock,
    //      unitsPerCase, reorderLevel, cost, price.
    // 3. Build a "machines" JSON array:
    //    - Loop over every machine in 'machines'.
    //    - Build a JSON object with: id, type (from m->typeName()), location, and
    //      a "slots" array where each slot has slotCode, productId, capacity, currentQty.
    //    - Saving typeName() is how the loader knows whether to rebuild a Snack or Drink machine.
    // 4. SAFE WRITE (protects against half-written files if the app crashes mid-save):
    //    - Write root.dump(2) to a temporary file (filePath + ".tmp") inside a { } block
    //      so the file closes automatically when the block ends. Check that writes succeeded.
    //    - Remove the old filePath (Windows std::rename won't overwrite an existing file).
    //    - Rename the .tmp file to filePath; return true if std::rename returned 0.
    (void)filePath; (void)inventory; (void)machines;
    return false;
}

bool loadRouteData(
    const std::string& filePath,
    Inventory& inventory,
    std::vector<std::unique_ptr<Machine>>& machines,
    std::string& error)
{
    // PSEUDOCODE:
    // 1. Open 'filePath' with std::ifstream. If it doesn't exist yet, set 'error'
    //    to a friendly message (e.g. "No save file yet") and return false.
    // 2. Wrap the parsing in a try { ... } catch (const std::exception& e) block:
    //    - Parse the file into a json object.
    //    - Load into TEMPORARY objects first (tempInv, tempMachines) so if anything
    //      is corrupt halfway through, your real inventory/machines stay untouched!
    //    - Loop over root.at("products"):
    //        - Extract all fields with .at(...).get<...>(), build a Product, set its ID,
    //          and add it to tempInv. If addProduct returns -1, set 'error' and return false.
    //    - Loop over root.at("machines"):
    //        - Read "type", "id", "location".
    //        - If type == "Snack" -> make_unique<SnackMachine>;
    //          else if type == "Drink" -> make_unique<DrinkMachine>;
    //          else -> set 'error' (unknown type) and return false (never silently guess).
    //        - Loop over its "slots": verify the slot's productId exists in tempInv
    //          and call m->addSlot(...). If either fails, set 'error' and return false.
    //        - Move the machine pointer into tempMachines.
    //    - If EVERYTHING succeeded, move tempInv -> inventory and tempMachines -> machines
    //      (this triggers your Inventory move assignment - zero copying!) and return true.
    // 3. In the catch block: set 'error' using e.what() and return false.
    (void)filePath; (void)inventory; (void)machines;
    error = "Storage not implemented yet";
    return false;
}
