// Giovanni Noriega
// COSC 1337 - RouteKit
// Web Server header (The "Waiter" connecting web/index.html to your C++ Brain)

#ifndef SERVER_H
#define SERVER_H

#include <memory>
#include <string>
#include <vector>
#include "Inventory.h"
#include "Machine.h"

// Function 1: Start the local HTTP server on 0.0.0.0:port (default 8080)
// - Serves web/index.html at http://localhost:8080
// - Exposes JSON API routes listed in docs/API.md
// - Saves to dataPath whenever inventory or machine data changes
void startWebServer(
    Inventory& inventory,
    std::vector<std::unique_ptr<Machine>>& machines,
    const std::string& dataPath,
    int port = 8080
);

#endif
