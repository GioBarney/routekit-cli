// Giovanni Noriega
// COSC 1337 - RouteKit
// Machine hierarchy  (Inheritance + Polymorphism + Abstract Base Class)
//
// THE BIG IDEA:
//   Every machine has an ID, a location and slots - that shared stuff lives ONCE in
//   the base class 'Machine'. What's DIFFERENT per machine type (its name, how
//   urgent a restock is) is a virtual function that each subclass overrides.
//   The rest of the program holds every machine as a 'Machine*' and never asks
//   "are you a snack or drink machine?" - C++ calls the right version at run time.
//   That is POLYMORPHISM. Adding a FridgeMachine later = one new class,
//   zero changes to PullSheet, Storage or the server.

#ifndef MACHINE_H
#define MACHINE_H

#include <string>

// One slot/coil inside a machine (e.g. A1 holds Doritos).
// 'struct' = a class whose members are public by default. Good for plain data.
struct Slot
{
    std::string slotCode;  // "A1", "B2" ...
    int productId = 0;     // which Product - stored as an ID, NOT a Product* (see the
                           // dangling-pointer rule in Inventory.h)
    int capacity = 0;      // max units the slot holds
    int currentQty = 0;    // units in it right now
    // The "= 0" defaults mean a Slot is never full of garbage numbers.

    // Units needed to fill this slot back up. Never negative.
    int deficit() const;
};

// ABSTRACT BASE CLASS - has pure virtual functions (= 0), so you can't create a
// plain 'Machine'. You can only create a SnackMachine or DrinkMachine.
class Machine
{
protected:
    // 'protected' = private to the outside world, but subclasses can use it.
    static const int MAX_SLOTS = 40;  // 'static const' = ONE shared constant for all
                                      // machines, not a copy per machine. Real snack
                                      // machines have ~30-40 coils.
    int id;
    std::string location;
    Slot slots[MAX_SLOTS];  // fixed-size array: no new/delete needed inside Machine
    int slotCount;          // how many of those slots are actually in use

    // Index of the slot with this code, or -1. Same DRY idea as Inventory::indexOf.
    int indexOfSlot(const std::string& code) const;

public:
    Machine(int machineId, const std::string& loc);

    // VIRTUAL DESTRUCTOR - REQUIRED in any base class used polymorphically.
    // WHY: we delete machines through a Machine* (unique_ptr<Machine> does this).
    //   Without 'virtual', only ~Machine() runs and the subclass part is never
    //   destroyed -> undefined behaviour. With it, the right destructor runs.
    virtual ~Machine() = default;

    // Copying is turned OFF (= delete). A copy of a Machine through a base pointer
    // would "slice" off the subclass part. We never need copies - machines are
    // owned by unique_ptr, which moves them instead.
    Machine(const Machine&) = delete;
    Machine& operator=(const Machine&) = delete;

    // ---- PURE VIRTUAL: every subclass MUST write these (or it won't compile) ----
    virtual std::string typeName() const = 0;     // "Snack" / "Drink"

    // Higher number = restock this machine first.
    // This is a BUSINESS RULE you choose - be ready to explain it in the demo.
    // e.g. Snack = total missing units; Drink = missing units * 1.5 because drinks
    // sell out faster in Texas heat and an empty drink machine loses more sales.
    virtual double restockPriority() const = 0;

    // ---- SLOT MANAGEMENT (same for every machine type, so NOT virtual) ----
    // Reject (false) if full, duplicate code, capacity <= 0, or qty outside 0..capacity.
    bool addSlot(const std::string& code, int productId, int capacity, int currentQty);

    // Set a slot's current quantity after counting it on site. False if bad code/qty.
    bool updateSlotQty(const std::string& code, int newQty);

    // Sum of deficit() over all slots in use.
    int totalDeficit() const;

    // Getters
    int getId() const;
    const std::string& getLocation() const;  // return by const reference = no string copy
    int getSlotCount() const;
    const Slot& getSlot(int index) const;     // index must be 0..slotCount-1
};

// SUBCLASS 1 - 'public Machine' means a SnackMachine IS-A Machine.
class SnackMachine : public Machine
{
public:
    SnackMachine(int machineId, const std::string& loc);
    // 'override' makes the compiler check the signature really matches the base
    // version. A typo becomes a compile error instead of a silent bug.
    std::string typeName() const override;
    double restockPriority() const override;
};

// SUBCLASS 2
class DrinkMachine : public Machine
{
public:
    DrinkMachine(int machineId, const std::string& loc);
    std::string typeName() const override;
    double restockPriority() const override;
};

#endif
