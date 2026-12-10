// Giovanni Noriega
// COSC 1337 - RouteKit
// Inventory implementation


#include "Inventory.h"
#include <utility>    // std::move, std::swap
#include <iostream>
// ---------------------------------------------------------------------------
// Helper: find the array index of a product ID (or -1)
// ---------------------------------------------------------------------------
int Inventory::indexOf(int id) const
{
    //Loop through items from 0 to count - 1.
    //If an item's ID matches 'id', return its index.
    //If the loop finishes without finding it, return -1.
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
    
    // 1. Get new capacity by doubling the current capacity
    int newCapacity = capacity * 2;
    if(capacity <= 0)
    {
        newCapacity = 4;
    }
    // 2. make a new dynamic array of products with the new capacity
    Product* newProduct = new Product[newCapacity];
    // 3. copy all the products from the old array to the new array
    for(int i = 0; i < count; i++)
    {
        newProduct[i] = items[i];
    }
    // 4. Free the OLD dynamic array so you don't leak memory.
    delete[] items;
    // 5. update the capacity and point the old pointer to the new array
    capacity = newCapacity;
    items = newProduct;
}

// ---------------------------------------------------------------------------
// Constructor
// ---------------------------------------------------------------------------
Inventory::Inventory(int initialCapacity)
    : items(nullptr), count(0), capacity(0), nextId(1)
    // ^ member initializer list: sets members BEFORE the body runs,
    //   so nothing is ever left holding garbage.
{
    // 1. Guard against bad input: if initialCapacity is less than 1, default it to 4.
    if (initialCapacity < 1){
        initialCapacity = 4;
    }
    // 2. Store that size in 'capacity'.
    capacity = initialCapacity;
    // 3. Allocate a dynamic array of 'capacity' Products and store it in 'items'.
    items = new Product[capacity];

}

// ---------------------------------------------------------------------------
// Rule of Five #1 - Destructor
// ---------------------------------------------------------------------------
Inventory::~Inventory()
{
    // 1. Free the dynamic array pointed to by 'items'.
    delete[] items;
}

// ---------------------------------------------------------------------------
// Rule of Five #2 - Copy constructor (deep copy)
// ---------------------------------------------------------------------------
Inventory::Inventory(const Inventory& other)
    : items(nullptr), count(other.count), capacity(other.capacity), nextId(other.nextId)
{
    // 1. Allocate OUR OWN dynamic array of size 'capacity' (this makes it a deep copy
    //    instead of two Inventories sharing the same pointer).
    Product* copy = new Product[capacity];
    // 2. Loop through 0 to count - 1 and COPY each product from 'other.items'
    //    into our 'items'. (Do NOT move here - 'other' still needs its own data!)
    for(int i = 0; i < count; i ++)
    {
        copy[i] = other.items[i];
    }
    
    items = copy;
}

// ---------------------------------------------------------------------------
// Rule of Five #3 - Copy assignment (copy-and-swap idiom)
// ---------------------------------------------------------------------------
Inventory& Inventory::operator=(const Inventory& other)
{

    // 1. Self-assignment guard: if 'this' is the same address as 'other', return *this.
    if (this == &other)
    {
        return *this;
    }
    // 2. Make a temporary local Inventory copy of 'other' (reuses your copy constructor!).
    Inventory temp(other);
    // 3. Swap each of our member variables (items, count, capacity, nextId) with the
    //    temporary copy's members.
    std::swap(this->items, temp.items);
    std::swap(this->count, temp.count);
    std::swap(this->capacity, temp.capacity);
    std::swap(this->nextId, temp.nextId);

    // 4. Return *this. (When the function ends, the temporary object's destructor
    //    automatically frees our OLD array!)
    //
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
    other.items = nullptr;
    other.count = 0;
    other.capacity = 0;
}

// ---------------------------------------------------------------------------
// Rule of Five #5 - Move assignment
// ---------------------------------------------------------------------------
Inventory& Inventory::operator=(Inventory&& other) noexcept
{

    // 1. Self-assignment guard: if 'this' is the same address as 'other', return *this.
    if (this == &other)
    {
        return *this;
    }
    // 2. Free our current 'items' array (safe to free first here because nothing below
    //    allocates memory or can throw).
    delete[] items;
    // 3. Copy other's pointer and numbers (items, count, capacity, nextId) into *this.
    items = other.items;
    count = other.count;
    capacity = other.capacity;
    nextId = other.nextId;

    // 4. Reset 'other' to empty (items = nullptr, count = 0, capacity = 0).
    other.items = nullptr;
    other.count = 0;
    other.capacity = 0;
    // 5. Return *this.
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
    if(p.getId() == 0)
    {
        p.setId(nextId);
    }
    else
    {
        int pIndex = indexOf(p.getId());
        if(pIndex != -1)
        {
            return -1;
        }
    }
    // 2. Keep 'nextId' ahead of all used IDs: if p's ID is >= nextId, bump nextId
    //    to p's ID + 1. (Prevents future ID collisions after loading IDs like 1, 2, 7.)
    if(p.getId() >= nextId)
    {
        nextId = p.getId() + 1;
    }
    // 3. If the array is full (count == capacity), call resize() first.
    if(count == capacity)
    {
        resize();
    }
    // 4. Move 'p' into the next open slot in 'items' and increment 'count'.
    int newId = p.getId(); 
    items[count] = std::move(p);
    count++;
    
    // 5. Return the ID of the product you just added.
    return newId;
}

// ---------------------------------------------------------------------------
// Find by ID (both versions reuse indexOf - no duplicated loops)
// ---------------------------------------------------------------------------
Product* Inventory::findById(int id)
{
    // 1. Call indexOf(id).
    int index = indexOf(id);
    // 2. If not found (-1), return nullptr; otherwise return the address of items[index].
    if (index == -1)
    {
        return nullptr;
    }
    else
    {
        return &items[index];
    }
}

const Product* Inventory::findById(int id) const
{
    // PSEUDOCODE: Same logic as the non-const findById above.
    // 1. Call indexOf(id).
    int index = indexOf(id);
    // 2. If not found (-1), return nullptr; otherwise return the address of items[index].
    if (index == -1)
    {
        return nullptr;
    }
    else
    {
        return &items[index];
    }
}

// ---------------------------------------------------------------------------
// Receive / remove stock
// ---------------------------------------------------------------------------
bool Inventory::receiveStock(int id, int amount)
{
    // PSEUDOCODE:
    // 1. Reject if amount is 0 or negative (return false).
    if(amount <= 0)
    {
        return false;
    }
    // 2. Look up the product with findById(id). If nullptr, return false.
    Product* prod = findById(id);
    if(prod == nullptr)
    {
        return false;
    }
    // 3. Add 'amount' to the product's stock (use your Product::operator+= or setter).
    int currentStock = prod->getStock() + amount;
    prod->setStock(currentStock);
    return true;
}

bool Inventory::removeStock(int id, int amount)
{
    // PSEUDOCODE:
    // 1. Reject if amount is 0 or negative (return false).
    if(amount <= 0)
    {
        return false;
    }
    // 2. Look up the product with findById(id). If nullptr, return false.
    Product* prod = findById(id);
    if(prod == nullptr)
    {
        return false;
    }
    // 3. Reject if amount is greater than the product's current stock (never go negative).
    if (amount > prod->getStock())
    {
        return false;
    }

    // 4. Subtract 'amount' from the product's stock and return true.
    //
    // WHY return bool instead of cout: Inventory doesn't know whether it's running in
    //   the console or behind the website. The caller decides how to display errors.
    int currentStock = prod->getStock() - amount;
    prod->setStock(currentStock);
    return true;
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

// ---------------------------------------------------------------------------
// Print inventory table
// ---------------------------------------------------------------------------
void Inventory::printInventory() const
{
    std::cout << "ID\tName\tCategory\tStock\tUnits/Case\tReorder Level\tCost\tPrice" << std::endl;
    for (int i = 0; i < count; ++i)
    {
        const Product& p = items[i];
        std::cout << p.getId() << "\t"
                  << p.getName() << "\t"
                  << p.getCategory() << "\t"
                  << p.getStock() << "\t"
                  << p.getUnitsPerCase() << "\t"
                  << p.getReorderLevel() << "\t"
                  << p.getCost() << "\t"
                  << p.getPrice() << std::endl;
    }
}

// ---------------------------------------------------------------------------
// Remove product from inventory
// ---------------------------------------------------------------------------
bool Inventory::removeProduct(int id)
{
    // 1. Look up the product with findById(id). If nullptr, return false.
    Product* prod = findById(id);
    if (prod == nullptr)
    {
        return false;
    }
    // 2. Shift all products after the found product one position to the left.
    int index = indexOf(id);
    for (int i = index; i < count - 1; ++i)
    {
        items[i] = std::move(items[i + 1]);
    }
    count--;
    return true;
}