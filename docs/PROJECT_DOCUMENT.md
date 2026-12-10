# RouteKit CLI — Project Documentation

**Author:** Giovanni Noriega  
**Course:** COSC 1337 — Programming Fundamentals II  
**Language:** C++17 (compiled with MSYS2 MinGW `g++`)  
**Repository:** `https://github.com/GioBarney/routekit-cli`

---

## 1. Project Overview & Problem Statement

**RouteKit CLI** is a C++17 vending-route and warehouse management tool built around a real-world operations problem: preparing a truck before driving a vending route.

When a vending operator services multiple machines in one trip, checking each machine separately causes two common mistakes:

1. **Double-counting warehouse stock:** Suppose Machine 1 needs 8 bags of *Flaming Hot Mix 35pk* and Machine 2 also needs 8 bags, while the warehouse only has 10 bags in stock. Checking each machine one at a time makes both look fine (`8 <= 10`), telling the driver to pack 16 bags that do not exist.
2. **Manual restock planning:** Operators have to manually convert loose units into full cases plus singles (e.g., 35-packs or 24-packs) and decide which machines are the highest priority to restock first.

**RouteKit CLI** solves this by tracking warehouse products in a custom dynamic array, modeling snack and drink machines with polymorphism, and generating a single combined **truck pull-sheet** that aggregates demand across the entire route before checking warehouse stock once.

---

## 2. Main Features

1. **Warehouse Inventory (`Product` + `Inventory`)**
   - Stores products with ID, name, category, stock count, units per case, reorder level, cost, and selling price.
   - Validates inputs so stock and reorder levels are never negative and units per case, cost, and price are always positive.
   - Manages products in a custom heap-allocated dynamic array (`Product* items`) that doubles automatically via `resize()` and implements the full **Rule of Five** (destructor, deep-copy constructor, copy-and-swap copy assignment, move constructor, and move assignment).
   - Supports auto-assigned product IDs, duplicate-ID rejection, ID lookups (`findById()`), and safe stock updates (`receiveStock()` / `removeStock()`).

2. **Polymorphic Vending Machine Hierarchy (`Slot`, `Machine`, `SnackMachine`, `DrinkMachine`)**
   - Uses an abstract base class `Machine` with pure virtual functions (`typeName()` and `restockPriority()`), a virtual destructor, and deleted copy operations to prevent object slicing.
   - Stores up to `MAX_SLOTS = 40` slots per machine and validates every slot addition or quantity update (`capacity > 0`, `0 <= currentQty <= capacity`, no duplicate slot codes).
   - Stores different machine types together in a `std::vector<std::unique_ptr<Machine>>` and computes restock priority polymorphically: `SnackMachine` uses `1.0x` total deficit, while `DrinkMachine` uses `1.5x` total deficit because drinks sell out faster.

3. **Combined Truck Pull-Sheet (`PullSheet`)**
   - Aggregates deficits per product across all machines on the route using `std::map<int, PullItem>`.
   - Checks warehouse stock **once** per product using a read-only `const Inventory&` reference so previewing a pull-sheet can never modify stock.
   - Calculates `packable = std::min(totalNeeded, stock)` and `shortage = totalNeeded - packable`, then splits `packable` into full cases (`/`) and loose singles (`%`).
   - Handles missing product IDs safely (`"UNKNOWN PRODUCT #<id>"`) instead of crashing on a null pointer.
   - Sorts the final pull-sheet with `std::sort` so the largest shortages appear at the top, with ties sorted alphabetically by product name.

---

## 3. File-by-File Code Explanation

### 3.1 `src/Product.h` & `src/Product.cpp`
Defines the `Product` class representing a single warehouse SKU.

- **Private members:** `name`, `category`, `stock`, `unitsPerCase`, `reorderLevel`, `cost`, `price`, `id`.
- **Constructors:**
  - `Product()` initializes safe defaults (`id = 0`, `stock = 0`, `unitsPerCase = 1`, `reorderLevel = 0`, `cost = 0`, `price = 0`).
  - `Product(n, cat, s, upc, rl, c, p, i)` validates each numeric field (`s >= 0`, `upc > 0`, `rl >= 0`, `c > 0`, `p > 0`) and falls back to safe values (`0` or `1`) if an invalid value is passed.
- **Getters & Setters:** Standard accessors plus `getCases()` (`stock / unitsPerCase`) and `getSingles()` (`stock % unitsPerCase`). Setters enforce the same validation rules so invariants stay intact.
- **Output:** `print()` displays the product's fields in a formatted row.

---

### 3.2 `src/Inventory.h` & `src/Inventory.cpp`
Defines the `Inventory` class, which owns the warehouse's products using manual heap memory management instead of `std::vector`.

- **Private members:**
  - `Product* items` — pointer to the dynamically allocated array on the heap.
  - `int count` — number of products currently stored.
  - `int capacity` — allocated array size before a resize is required.
  - `int nextId` — next auto-assigned product ID (starts at `1`).
- **Private helpers:**
  - `indexOf(int id) const` — linear search over `0..count - 1` returning the array index or `-1` if not found (shared by `findById`, `addProduct`, `receiveStock`, and `removeStock`).
  - `resize()` — computes `int newCapacity = capacity * 2;`, checks `if (capacity <= 0) { newCapacity = 4; }` (guarding against resizing a moved-from `Inventory` whose capacity was reset to `0`), allocates `new Product[newCapacity]`, copies all `count` products into `newProduct`, calls `delete[] items` to prevent memory leaks, and updates `capacity` and `items`.
- **Rule of Five:**
  1. **Destructor (`~Inventory()`):** Calls `delete[] items;` to free heap memory.
  2. **Copy Constructor (`Inventory(const Inventory& other)`):** Allocates a separate `Product` array of `other.capacity` and deep-copies every element so two `Inventory` objects never share the same pointer.
  3. **Copy Assignment (`operator=(const Inventory& other)`):** Guards against self-assignment (`if (this == &other)`), then uses the **copy-and-swap idiom** — builds `Inventory temp(other)` and swaps `items`, `count`, `capacity`, and `nextId` individually with `std::swap`, letting `temp`'s destructor free the old array.
  4. **Move Constructor (`Inventory(Inventory&& other) noexcept`):** Steals `other.items` and metadata in O(1), then resets `other.items = nullptr`, `other.count = 0`, and `other.capacity = 0`.
  5. **Move Assignment (`operator=(Inventory&& other) noexcept`):** Guards self-assignment, calls `delete[] items`, steals `other`'s pointer and fields, and resets `other` to empty.
- **Core Operations:**
  - `addProduct(Product p)` — assigns `nextId` if `p.getId() == 0` (or rejects duplicates by returning `-1`), advances `nextId` if needed, calls `resize()` when `count == capacity`, and moves `p` into `items[count++]`.
  - `findById(int id)` (mutable and `const` overloads) — returns `&items[index]` or `nullptr`. Because `resize()` can relocate `items`, other classes store integer product IDs instead of raw `Product*` pointers to avoid dangling pointers.
  - `receiveStock(int id, int amount)` / `removeStock(int id, int amount)` — reject non-positive amounts, missing IDs, or removals larger than current stock so stock can never go negative.
  - `getCount()`, `getCapacity()`, `getAt(int index)` — read-only accessors for iteration.

---

### 3.3 `src/Machine.h` & `src/Machine.cpp`
Defines `Slot`, the abstract base class `Machine`, and two concrete subclasses.

- **`struct Slot`:** Holds `slotCode` (e.g., `"A1"`, `"100"`), `productId` (integer ID, not a pointer), `capacity`, and `currentQty`. `Slot::deficit()` returns `capacity - currentQty` when `currentQty < capacity`, otherwise `0`.
- **`class Machine` (Abstract Base Class):**
  - Stores `static const int MAX_SLOTS = 40`, `id`, `location`, `Slot slots[MAX_SLOTS]`, and `slotCount`.
  - Declares `virtual ~Machine() = default;` so deleting through a `Machine*` / `std::unique_ptr<Machine>` runs the derived destructor properly.
  - Deletes copy constructor and copy assignment (`= delete`) to prevent object slicing.
  - `addSlot(code, productId, capacity, currentQty)` rejects full machines, empty codes, non-positive IDs/capacities, out-of-range quantities (`currentQty < 0 || currentQty > capacity`), and duplicate codes, then inserts using C++17 aggregate initialization (`Slot{code, productId, capacity, currentQty}`).
  - `updateSlotQty(code, newQty)` updates a slot's quantity after validating the code and bounds.
  - `totalDeficit()` sums `slots[i].deficit()` across all active slots.
  - Pure virtual functions: `typeName() const = 0` and `restockPriority() const = 0`.
- **Subclasses:**
  - `SnackMachine`: `typeName()` returns `"Snack"`; `restockPriority()` returns `(double)totalDeficit()`.
  - `DrinkMachine`: `typeName()` returns `"Drink"`; `restockPriority()` returns `totalDeficit() * 1.5`.

---

### 3.4 `src/PullSheet.h` & `src/PullSheet.cpp`
Defines `struct PullItem` and `generatePullSheet()`, which builds the truck packing list in three stages:

- **Step 1 — Aggregate across machines:** Creates `std::map<int, PullItem> byProduct` keyed by `productId`. Loops over every machine in `machines` and every slot in that machine, skips full slots (`slot.deficit() == 0`), adds `slot.deficit()` to `byProduct[slot.productId].totalNeeded`, and records `m->getId()` in `machineIds`.
- **Step 2 — Check warehouse stock once & split into cases/singles:** Loops through `byProduct` and calls `inventory.findById(item.productId)` on the `const Inventory&`.
  - If `prod == nullptr`, sets `item.productName = "UNKNOWN PRODUCT #" + std::to_string(item.productId)` and `item.shortage = item.totalNeeded`.
  - Otherwise, sets `item.packable = std::min(item.totalNeeded, prod->getStock())` and `item.shortage = item.totalNeeded - item.packable`. If `unitsPerCase > 0`, computes `cases = packable / upc` and `singles = packable % upc` (with an `else` fallback to avoid divide-by-zero).
  - Pushes every `PullItem` into `result`.
- **Step 3 — Sort for actionability:** Calls `std::sort` with a lambda comparator that orders items by descending `shortage` (`a.shortage > b.shortage`), breaking ties alphabetically by `productName` (`a.productName < b.productName`).

*(Note: `exportPullSheetToFile()` is currently a stub reserved for future work.)*

---

### 3.5 `src/main.cpp`
Runs the end-to-end demonstration of all three core systems:

1. Populates `Inventory inventory(5)` with 5 vending products (*Flaming Hot Mix 35pk*, *Coke Can 35pk*, *Fiesta Favorites Mix 35pk*, *Chips Ahoy 24pk*, *Ozarka Water 40pk*).
2. Creates one `SnackMachine` (ID 1, Break Room) and one `DrinkMachine` (ID 2, Break Room) inside `std::vector<std::unique_ptr<Machine>> machines`, configuring slots so multiple machines share products.
3. Prints the **Warehouse Inventory**, **Machines** (demonstrating polymorphic `typeName()` and `restockPriority()`), and the sorted **Truck Pull Sheet** from `generatePullSheet(inventory, machines)`.
4. An interactive CLI menu loop (`menu()`, `getChoice()`, `snackAmount()`, `fillSnacks()`) was started but is currently commented out and left for future work.

---

## 4. How to Build & Run

From the project root (`RouteKit-CLI/`), compile with MSYS2 MinGW `g++` (C++17):

```bash
g++ -std=c++17 -Wall -Wextra -Isrc src/main.cpp src/Product.cpp src/Inventory.cpp src/Machine.cpp src/PullSheet.cpp src/Storage.cpp -o build/routekit.exe
./build/routekit.exe
```

Or use the included build script (`bash build.sh`).

---

## 5. Sample Output (After `main.cpp` Drink-Slot Fix)

With `DrinkMachine` slot capacities set to `20` and slot `"102"` set to quantity `12` (deficit `8`):

- **SnackMachine (ID 1, Break Room):** A1 needs 8 (*Flaming Hot Mix*), A2 needs 6 (*Fiesta Favorites*), A3 needs 10 (*Chips Ahoy*), A4 is full (0) -> **Total Deficit: 24, Restock Priority: 24**
- **DrinkMachine (ID 2, Break Room):** 100 needs 10 (*Coke Can*), 101 needs 15 (*Ozarka Water*), 102 needs 8 (*Flaming Hot Mix*), 103 needs 20 (*Fiesta Favorites*) -> **Total Deficit: 53, Restock Priority: 79.5**

```text
=== WAREHOUSE INVENTORY ===
||          NAME          ||  ||  CATEGORY  ||  ||  STOCK  ||  ||  Units Per Case  ||  || ReOrder Level  ||  ||  COST  ||  ||  PRICE  ||
||  Flaming Hot Mix 35pk  ||  ||  Snacks  ||  ||  10  ||  ||  35  ||  ||  5  ||  ||  2  ||  ||  3  ||
... (5 products total: Flaming Hot Mix 35pk [10], Coke Can 35pk [20], Fiesta Favorites Mix 35pk [15], Chips Ahoy 24pk [12], Ozarka Water 40pk [25])

=== MACHINES ===
Machine ID: 1, Location: Break Room, Type: Snack, Total Deficit: 24, Restock Priority: 24
Machine ID: 2, Location: Break Room, Type: Drink, Total Deficit: 53, Restock Priority: 79.5

=== TRUCK PULL SHEET ===
Product: Fiesta Favorites Mix 35pk, Total Needed: 26, Packable: 15, Cases: 0, Singles: 15, Shortage: 11
Product: Flaming Hot Mix 35pk, Total Needed: 16, Packable: 10, Cases: 0, Singles: 10, Shortage: 6
Product: Chips Ahoy 24pk, Total Needed: 10, Packable: 10, Cases: 0, Singles: 10, Shortage: 0
Product: Coke Can 35pk, Total Needed: 10, Packable: 10, Cases: 0, Singles: 10, Shortage: 0
Product: Ozarka Water 40pk, Total Needed: 15, Packable: 15, Cases: 0, Singles: 15, Shortage: 0
```

**Key highlights in the output:**
- **Cross-machine aggregation & shortage detection:** *Flaming Hot Mix 35pk* is needed by both Machine 1 (`8`) and Machine 2 (`8`). RouteKit combines them into **Total Needed: 16**, caps **Packable: 10** at warehouse stock, and flags **Shortage: 6**. Likewise, *Fiesta Favorites Mix 35pk* combines `6 + 20 = 26` against stock `15`, flagging **Shortage: 11**.
- **Priority sorting:** Both shortage items float to the top (`Shortage: 11`, then `Shortage: 6`), followed by the three zero-shortage items in alphabetical order.
- **Polymorphism:** Both machines live in one `std::vector<std::unique_ptr<Machine>>`, yet `DrinkMachine` automatically calculates `53 * 1.5 = 79.5` while `SnackMachine` calculates `24`.

---

## 6. Testing & Edge Cases

A written test plan (not yet automated; `Actual` and `Pass?` columns pending execution) with 11 test cases lives in `docs/TEST_PLAN.md`, covering:
- **Inventory:** auto-assigned IDs, `resize()` growth without data loss, `findById()` after resize, deep copy independence, and rejecting `removeStock()` below zero.
- **Machines:** rejecting invalid slots (`currentQty > capacity`, duplicate codes), `Slot::deficit()` and `totalDeficit()`, and polymorphic `typeName()`/`restockPriority()`.
- **Pull-Sheet:** cross-machine aggregation without double-counting, case/single division and modulo math, shortage-first sorting, `unitsPerCase == 0` divide-by-zero protection, and unknown product ID fallback.

---

## 7. AI Usage Summary

AI tools (Claude and Gemini) were used as tutors and code reviewers throughout the project, documented across **14 entries** (including **3 AI-wrong entries**) in `docs/AI_LOG.md`.

- **How AI helped:** Generated initial header scaffolds and pseudocode comments, explained C++ concepts (`cin.fail()`, Rule of Five, `std::map<int, PullItem>`, C++17 `Slot{...}` aggregate initialization), and reviewed my C++ implementations line by line.
- **What I wrote and fixed myself:** Implemented the function bodies across `Product.cpp`, `Inventory.cpp`, `Machine.cpp`, `PullSheet.cpp`, and `main.cpp` (for example, `Inventory::resize()` took 4 iterations of writing and debugging before getting the allocation, copy, `delete[]`, and pointer swap order right).
- **Times AI was wrong (from `docs/AI_LOG.md`):**
  1. **Entry 1 (Proposal status):** AI claimed my proposal was only a skeleton and not submitted yet, when I had already submitted it and received instructor approval.
  2. **Entry 11 (`std::swap` explanation):** When writing copy-and-swap in `Inventory::operator=`, Gemini gave the wrong reason why `std::swap(*this, temp)` fails (claiming it would recurse into copy assignment instead of calling C++11 move operations, which were still empty). Cross-checking with Claude caught the mistake.
  3. **Entry 12 (`resize()` after move):** The AI's earlier `resize()` pseudocode assumed `capacity` was always at least `1` and just doubled `capacity * 2`. When I asked why the move constructor resets `other.capacity = 0`, it exposed a real bug: resizing a moved-from `Inventory` would compute `0 * 2 = 0` and allocate a zero-size array. I added the `if (capacity <= 0) newCapacity = 4;` guard in `src/Inventory.cpp`.

---

## 8. Future Work

The repository already includes scaffold files for planned next phases beyond the core CLI:
- **JSON persistence (`src/Storage.cpp`):** Saving and loading `Inventory` and `Machine` data to/from disk using `nlohmann/json`.
- **Pull-sheet file export (`exportPullSheetToFile()` in `src/PullSheet.cpp`):** Writing a printable pull-sheet table to `data/pull_sheet.txt`.
- **Automated test runner (`tests/run_tests.cpp`):** Turning the 11 cases in `docs/TEST_PLAN.md` into executable assertions.
- **Local web dashboard (`src/server.cpp` + `web/index.html`):** Exposing the C++ core over `cpp-httplib` so the route can be viewed from a phone or browser.
