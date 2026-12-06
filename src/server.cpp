// Giovanni Noriega
// COSC 1337 - RouteKit
// Web server - the "waiter" between web/index.html and your C++ classes.
//
// HOW A CLICK BECOMES C++:
//   Browser button -> fetch('/api/inventory') -> HTTP request over the network
//   -> httplib calls the matching route below -> route calls Inventory/Machine
//   -> result turned into JSON -> sent back -> JavaScript draws it on the page.
//
// This file is compiled SEPARATELY by build.sh because httplib.h is ~20,000 lines
// and takes ~8 s to compile. Editing other files won't recompile this one.

#include "server.h"
#include "PullSheet.h"
#include "Storage.h"
#include <algorithm>
#include <iostream>
#include <mutex>
// TODO: after downloading include/httplib.h and include/json.hpp, uncomment:
// #include "httplib.h"
// #include "json.hpp"
// using json = nlohmann::json;

// ===========================================================================
// TOOLBOX FOR THIS FILE (new C++ / web concepts):
//
// 1. std::mutex + std::lock_guard  (thread safety, from <mutex>)
//      httplib handles each HTTP request on its own thread. If your phone and laptop
//      click at the exact same moment, two threads would edit Inventory at once
//      ("data race") -> wrong numbers or a crash.
//      Create ONE  std::mutex dataLock;  in startWebServer, then put:
//          std::lock_guard<std::mutex> guard(dataLock);
//      as the FIRST line of every route. Only one request runs at a time, and the
//      lock unlocks automatically when the route finishes (RAII).
//
// 2. cpp-httplib routes (GET and POST):
//      httplib::Server svr;
//      svr.set_mount_point("/", "./web");      // serves web/index.html automatically
//      svr.Get("/api/example", [&](const httplib::Request& req, httplib::Response& res) {
//          res.set_content(someJson.dump(), "application/json");
//      });
//      [&] means the lambda can access inventory, machines, dataLock by reference.
//      Use svr.Post(...) the same way for routes that change data.
//
// 3. Capturing an ID from a URL (raw string regex):
//      Use R"(/api/things/(\d+)/action)"  <- R"(...)" keeps backslashes literal.
//      Inside the route, req.matches[1] holds the captured digits as a string
//      (convert with std::stoi).
//      Query params like ?machines=1,3 are read with req.get_param_value("machines").
//
// 4. Safe POST JSON parsing:
//      json::parse(req.body, nullptr, false)  returns a discarded json instead of
//      throwing on syntax errors (check body.is_discarded() || !body.is_object()).
//      STILL wrap POST bodies in try/catch (const std::exception& e) because .at(),
//      .get<int>(), and std::stoi() can still throw on missing/wrong-type fields!
//
// 5. HTTP status codes: 200 = OK, 201 = Created, 400 = bad input,
//      404 = not found, 409 = conflict/duplicate, 500 = server/save error.
// ===========================================================================

// PSEUDOCODE - HELPER FUNCTIONS (write these above startWebServer so routes stay short):
//   1. productToJson(const Product& p)
//        Convert one Product into the JSON shape defined in docs/API.md
//        (include computed fields: cases, singles, isLowStock).
//   2. machineToJson(const Machine& m)
//        Convert one Machine + its slots into the JSON shape in docs/API.md
//        (include type, priority, totalDeficit, and slots array).
//   3. sendError(httplib::Response& res, int status, const std::string& msg)
//        Set res.status and reply with JSON {"error": msg}.

void startWebServer(
    Inventory& inventory,
    std::vector<std::unique_ptr<Machine>>& machines,
    const std::string& dataPath,
    int port)
{
    // PSEUDOCODE:
    // 1. Create a std::mutex to protect 'inventory' and 'machines' across threads.
    // 2. Create an httplib::Server and mount "/" to "./web" so the browser can load
    //    web/index.html. (Always run the exe from the project root so "./web" is found.)
    // 3. Register all 6 API routes matching docs/API.md (lock mutex at the top of each!):
    //      - GET  /api/inventory
    //          Loop through inventory, build a JSON array using productToJson, return it.
    //      - POST /api/inventory
    //          Parse JSON safely (in try/catch), build a new Product (id = 0 so Inventory
    //          assigns nextId), add it, saveRouteData, return 201 + the new product JSON.
    //      - POST /api/inventory/:id/receive  (use R"(...)" regex for digits)
    //          Parse id + amount, call receiveStock, saveRouteData, return updated product
    //          (or 404 if id not found, 400 if amount <= 0).
    //      - GET  /api/machines
    //          Build a temporary vector of const Machine* pointers, sort it by
    //          restockPriority() highest-first (don't reorder the real machines vector),
    //          convert each with machineToJson, and return the JSON array.
    //      - POST /api/machines/:id/slot  (use R"(...)" regex for digits)
    //          Find the machine by id (404 if missing), parse slotCode + newQty,
    //          call updateSlotQty (400 if invalid), saveRouteData, return updated machine.
    //      - GET  /api/pullsheet  (optional ?machines=1,3 query param)
    //          Parse any comma-separated machine IDs into a vector<int>, call
    //          generatePullSheet(...), convert each PullItem to JSON, and return the array.
    // 4. Print the URL to cout and start listening on "0.0.0.0" and 'port'.
    //    ("0.0.0.0" lets your phone on the same Wi-Fi connect too; allow Private
    //     networks only in Windows Firewall. Never expose without a login.)

    (void)inventory; (void)machines; (void)dataPath;
    std::cout << "Web server not wired yet (port " << port << "). Follow TODOs in src/server.cpp\n";
}
