// Giovanni Noriega
// COSC 1337 - RouteKit
// Inventory implementation
//
// HOW TO WORK THROUGH THIS FILE:
//   Do the functions top to bottom. After each one, compile (bash build.sh test)
//   and run the matching test in tests/run_tests.cpp. Small steps = small bugs.

#include "Inventory.h"
#include <utility>    // std::move, std::swap

// ---------------------------------------------------------------------------
// Helper: find the array index of a product ID (or -1)
// ---------------------------------------------------------------------------
int Inventory::indexOf(int id) const
{
    // PSEUDOCODE:
    // - Loop through items from 0 to count - 1.
    // - If an item's ID matches 'id', return its index.
    // - If the loop finishes without finding it, return -1.
    for (int i = 0; i < count; i++)
    {
        if (items[i].getId() == id)
        {
            return i;
        }
    }
    (void)id;
    return -1;
}

// ---------------------------------------------------------------------------
// Helper: double the array when it's full
// ---------------------------------------------------------------------------
void Inventory::resize()
{
    // PSEUDOCODE:
    // 1. Calculate the new capacity by doubling the current capacity.
    //    (The constructor guarantees capacity is always at least 1.)
    capacity *= 2;
    // 2. Allocate a brand-new dynamic array of Products on the heap with that new size.
    Product* newProduct = new Product[capacity];
    // 3. Loop through every existing product (0 up to count - 1) and move it
    //    from the old array into the new array.
    for(int i = 0; i < count; i++)
    {
        newProduct[i] = items[i];
    }
    // 4. Free the OLD dynamic array so you don't leak memory.
    delete[] items;
    items = nullptr;
    // 5. Point 'items' to the new array and update 'capacity' to the new size.
    //
    // ORDER MATTERS: Allocate the new array BEFORE freeing the old one. If 'new'
    //   fails (out of memory), it throws and your old data is still safe.
    //
    items = newProduct;
    newProduct = nullptr;
    // TOOLBOX - std::move(x) (from <utility>):
    //   Normally  a = b;  COPIES b (duplicating every character in its strings).
    //   Writing   a = std::move(b);  tells C++ "I'm done with b, just steal its
    //   internal memory pointers instead of copying." Faster when b is about to be deleted.
}

// ---------------------------------------------------------------------------
// Constructor
// ---------------------------------------------------------------------------
Inventory::Inventory(int initialCapacity)
    : items(nullptr), count(0), capacity(0), nextId(1)
    // ^ member initializer list: sets members BEFORE the body runs,
    //   so nothing is ever left holding garbage.
{
    // PSEUDOCODE:
    // 1. Guard against bad input: if initialCapacity is less than 1, default it to 4.
    // 2. Store that size in 'capacity'.
    // 3. Allocate a dynamic array of 'capacity' Products and store it in 'items'.
    (void)initialCapacity;
}

// ---------------------------------------------------------------------------
// Rule of Five #1 - Destructor
// ---------------------------------------------------------------------------
Inventory::~Inventory()
{
    // PSEUDOCODE:
    // 1. Free the dynamic array pointed to by 'items'.
    //
    // REMEMBER: Memory allocated with new[] MUST be freed with delete[] (with brackets)
    //   so every Product's destructor runs. Calling delete[] on nullptr is safe.
}

// ---------------------------------------------------------------------------
// Rule of Five #2 - Copy constructor (deep copy)
// ---------------------------------------------------------------------------
Inventory::Inventory(const Inventory& other)
    : items(nullptr), count(other.count), capacity(other.capacity), nextId(other.nextId)
{
    // PSEUDOCODE:
    // 1. Allocate OUR OWN dynamic array of size 'capacity' (this makes it a deep copy
    //    instead of two Inventories sharing the same pointer).
    // 2. Loop through 0 to count - 1 and COPY each product from 'other.items'
    //    into our 'items'. (Do NOT move here - 'other' still needs its own data!)
}

// ---------------------------------------------------------------------------
// Rule of Five #3 - Copy assignment (copy-and-swap idiom)
// ---------------------------------------------------------------------------
Inventory& Inventory::operator=(const Inventory& other)
{
    // PSEUDOCODE:
    // 1. Self-assignment guard: if 'this' is the same address as 'other', return *this.
    // 2. Make a temporary local Inventory copy of 'other' (reuses your copy constructor!).
    // 3. Swap each of our member variables (items, count, capacity, nextId) with the
    //    temporary copy's members.
    // 4. Return *this. (When the function ends, the temporary object's destructor
    //    automatically frees our OLD array!)
    //
    // WHY copy-and-swap instead of "delete[] items first, then copy":
    //   If allocation fails halfway through, deleting first would destroy your old data.
    //   Copy-and-swap only changes *this after the copy fully succeeded.
    //
    // TOOLBOX - std::swap(a, b) (from <utility>):
    //   Exchanges the values of two variables in one line:  std::swap(x, y);
    (void)other;
    return *this;
}

// ---------------------------------------------------------------------------
// Rule of Five #4 - Move constructor (steal, don't copy)
// ---------------------------------------------------------------------------
Inventory::Inventory(Inventory&& other) noexcept
    : items(other.items), count(other.count), capacity(other.capacity), nextId(other.nextId)
{
    // The initializer list above ALREADY stole other's pointer and numbers.
    //
    // PSEUDOCODE:
    // 1. Reset 'other' to an empty state (pointer to nullptr, count and capacity to 0)
    //    so when 'other' is destroyed, its destructor does NOT delete the array we stole.
}

// ---------------------------------------------------------------------------
// Rule of Five #5 - Move assignment
// ---------------------------------------------------------------------------
Inventory& Inventory::operator=(Inventory&& other) noexcept
{
    // PSEUDOCODE:
    // 1. Self-assignment guard: if 'this' is the same address as 'other', return *this.
    // 2. Free our current 'items' array (safe to free first here because nothing below
    //    allocates memory or can throw).
    // 3. Copy other's pointer and numbers (items, count, capacity, nextId) into *this.
    // 4. Reset 'other' to empty (items = nullptr, count = 0, capacity = 0).
    // 5. Return *this.
    (void)other;
    return *this;
}

// ---------------------------------------------------------------------------
// Add a product -> returns new ID, or -1
// ---------------------------------------------------------------------------
int Inventory::addProduct(Product p)
{
    // PSEUDOCODE:
    // 1. Handle the product's ID:
    //    - If p's ID is 0 (brand-new product), assign it 'nextId'.
    //    - Otherwise (loaded from file), check if that ID already exists using indexOf;
    //      if it's already taken, reject it by returning -1.
    // 2. Keep 'nextId' ahead of all used IDs: if p's ID is >= nextId, bump nextId
    //    to p's ID + 1. (Prevents future ID collisions after loading IDs like 1, 2, 7.)
    // 3. If the array is full (count == capacity), call resize() first.
    // 4. Move 'p' into the next open slot in 'items' and increment 'count'.
    // 5. Return the ID of the product you just added.
    (void)p;
    return -1;
}

// ---------------------------------------------------------------------------
// Find by ID (both versions reuse indexOf - no duplicated loops)
// ---------------------------------------------------------------------------
Product* Inventory::findById(int id)
{
    // PSEUDOCODE:
    // 1. Call indexOf(id).
    // 2. If not found (-1), return nullptr; otherwise return the address of items[index].
    (void)id;
    return nullptr;
}

const Product* Inventory::findById(int id) const
{
    // PSEUDOCODE: Same logic as the non-const findById above.
    (void)id;
    return nullptr;
}

// ---------------------------------------------------------------------------
// Receive / remove stock
// ---------------------------------------------------------------------------
bool Inventory::receiveStock(int id, int amount)
{
    // PSEUDOCODE:
    // 1. Reject if amount is 0 or negative (return false).
    // 2. Look up the product with findById(id). If nullptr, return false.
    // 3. Add 'amount' to the product's stock (use your Product::operator+= or setter).
    // 4. Return true.
    (void)id; (void)amount;
    return false;
}

bool Inventory::removeStock(int id, int amount)
{
    // PSEUDOCODE:
    // 1. Reject if amount is 0 or negative (return false).
    // 2. Look up the product with findById(id). If nullptr, return false.
    // 3. Reject if amount is greater than the product's current stock (never go negative).
    // 4. Subtract 'amount' from the product's stock and return true.
    //
    // WHY return bool instead of cout: Inventory doesn't know whether it's running in
    //   the console or behind the website. The caller decides how to display errors.
    (void)id; (void)amount;
    return false;
}

// ---------------------------------------------------------------------------
// Getters
// ---------------------------------------------------------------------------
int Inventory::getCount() const    { return count; }
int Inventory::getCapacity() const { return capacity; }

const Product& Inventory::getAt(int index) const
{
    // No bounds check on purpose: only loops written as 0..getCount()-1 call this.
    // (Optional upgrade: if index is out of range, throw std::out_of_range.)
    return items[index];
}
