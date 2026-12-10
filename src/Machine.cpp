// Giovanni Noriega
// COSC 1337 - RouteKit
// Machine implementation

#include "Machine.h"

// ---------------------------------------------------------------------------
// Slot
// ---------------------------------------------------------------------------
int Slot::deficit() const
{
    // Return how many units are missing to fill this slot (never negative)
    if (currentQty < capacity)
    {
        return capacity - currentQty;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Machine (base class)
// ---------------------------------------------------------------------------
Machine::Machine(int machineId, const std::string& loc)
    : id(machineId), location(loc), slotCount(0)
{
}

int Machine::indexOfSlot(const std::string& code) const
{
    // Find slot index by code (e.g. "A1"), or -1 if not found
    for (int i = 0; i < slotCount; i++)
    {
        if (slots[i].slotCode == code)
        {
            return i;
        }
    }
    return -1;
}

bool Machine::addSlot(const std::string& code, int productId, int capacity, int currentQty)
{
    // Reject if machine is full, values are invalid, or slot code already exists
    if (slotCount >= MAX_SLOTS || code.empty() || productId <= 0 || capacity <= 0 ||
        currentQty < 0 || currentQty > capacity || indexOfSlot(code) != -1)
    {
        return false;
    }
    // Add the new slot and increment slotCount
    slots[slotCount] = Slot{code, productId, capacity, currentQty};
    slotCount++;
    return true;
}

bool Machine::updateSlotQty(const std::string& code, int newQty)
{
    // Look up slot by code
    int slotIndex = indexOfSlot(code);
    if(slotIndex == -1)
    {
        return false;
    }
    // Reject negative quantities or values above capacity
    if(newQty < 0 || newQty > slots[slotIndex].capacity)
    {
        return false;
    }
    slots[slotIndex].currentQty = newQty;
    return true;
}

int Machine::totalDeficit() const
{
    // Add up missing units across all active slots
    int total = 0;
    for(int i = 0; i < slotCount; i++)
    {
        total += slots[i].deficit();
    }
    return total;
}

int Machine::getId() const                     { return id; }
const std::string& Machine::getLocation() const { return location; }
int Machine::getSlotCount() const              { return slotCount; }
const Slot& Machine::getSlot(int index) const  { return slots[index]; }

// ---------------------------------------------------------------------------
// SnackMachine (inherits from Machine)
// ---------------------------------------------------------------------------
SnackMachine::SnackMachine(int machineId, const std::string& loc)
    : Machine(machineId, loc) {}

std::string SnackMachine::typeName() const
{
    return "Snack";
}

double SnackMachine::restockPriority() const
{
    // Snacks use 1x total deficit as priority
    return (double)totalDeficit();
}

// ---------------------------------------------------------------------------
// DrinkMachine (inherits from Machine)
// ---------------------------------------------------------------------------
DrinkMachine::DrinkMachine(int machineId, const std::string& loc)
    : Machine(machineId, loc) {}

std::string DrinkMachine::typeName() const
{
    return "Drink";
}

double DrinkMachine::restockPriority() const
{
    // Drinks sell faster, so weight priority at 1.5x total deficit
    return totalDeficit() * 1.5;
}
