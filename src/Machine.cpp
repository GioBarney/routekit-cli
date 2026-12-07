// Giovanni Noriega
// COSC 1337 - RouteKit
// Machine implementation

#include "Machine.h"

// ---------------------------------------------------------------------------
// Slot
// ---------------------------------------------------------------------------
int Slot::deficit() const
{
    // PSEUDOCODE:
    // - If currentQty is less than capacity, return how many units are missing
    //   (capacity minus currentQty).
    if (currentQty < capacity)
    {
        return capacity - currentQty;
    }
    // - Otherwise return 0.
    // WHY guard against currentQty > capacity: a plain subtraction could return a
    //   negative number and quietly mess up the pull-sheet totals.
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
    // PSEUDOCODE:
    // - Loop from 0 to slotCount - 1.
    for (int i = 0; i < slotCount; i++)
    {
        // - If slots[i].slotCode matches 'code', return i.
        if (slots[i].slotCode == code)
        {
            return i;
        }
    }
    // - If not found after the loop, return -1.
    return -1;
}

bool Machine::addSlot(const std::string& code, int productId, int capacity, int currentQty)
{
    // PSEUDOCODE:
    // 1. Validate everything first (return false if ANY of these are true):
    //    - Machine is already full (slotCount >= MAX_SLOTS)
    //    - code is empty
    //    - productId <= 0 or capacity <= 0
    //    - currentQty < 0 or currentQty > capacity
    //    - A slot with this 'code' already exists (use indexOfSlot)
    if (slotCount >= MAX_SLOTS || code.empty() || productId <= 0 || capacity <= 0 ||
        currentQty < 0 || currentQty > capacity || indexOfSlot(code) != -1)
    {
        return false;
    }
    // 2. Store a new Slot with those 4 values at slots[slotCount].
    slots[slotCount] = Slot{code, productId, capacity, currentQty};
    // 3. Increment slotCount and return true.
    slotCount++;
    // WHY validate here instead of only in main: the website and file loader also
    //   call addSlot, so validating in ONE place protects every path into the data.
    return true;
}

bool Machine::updateSlotQty(const std::string& code, int newQty)
{

    // 1. Find the slot's index using indexOfSlot(code). If not found, return false.
    int slotIndex = indexOfSlot(code);
    if(slotIndex == -1)
    {
        return false;
    }
    // 2. Reject if newQty is negative or greater than that slot's capacity.
    if(newQty < 0 || newQty > slots[slotIndex].capacity)
    {
        return false;
    }
    // 3. Update that slot's currentQty to newQty and return true.
    slots[slotIndex].currentQty = newQty;
    return true;
}

int Machine::totalDeficit() const
{
    // - Start a running total at 0.
    // - Loop over all active slots (0 to slotCount - 1) and add each slot's deficit().
    // - Return the total.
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
// SnackMachine
// ---------------------------------------------------------------------------
// ": Machine(machineId, loc)" calls the BASE constructor first - the base part of
// an object is always built before the subclass part.
SnackMachine::SnackMachine(int machineId, const std::string& loc)
    : Machine(machineId, loc) {}

std::string SnackMachine::typeName() const
{
    // PSEUDOCODE: Return the string "Snack".
    return "Snack";
}

double SnackMachine::restockPriority() const
{
    // PSEUDOCODE: Return this machine's totalDeficit() as a double.
    // (totalDeficit() is inherited from Machine, so you can call it directly!)
    return (double)totalDeficit();
}

// ---------------------------------------------------------------------------
// DrinkMachine
// ---------------------------------------------------------------------------
DrinkMachine::DrinkMachine(int machineId, const std::string& loc)
    : Machine(machineId, loc) {}

std::string DrinkMachine::typeName() const
{
    // PSEUDOCODE: Return the string "Drink".
    return "Drink";
}

double DrinkMachine::restockPriority() const
{
    // PSEUDOCODE: Drinks sell faster, so return totalDeficit() * 1.5.
    return totalDeficit() * 1.5;
}
