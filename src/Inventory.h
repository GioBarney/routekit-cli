// Giovanni Noriega
// COSC 1337 - RouteKit
// Inventory header  (Dynamic Array + Rule of FIVE)
//
// WHAT THIS CLASS IS:
//   The warehouse. It owns every Product in the stockroom and keeps them in a
//   dynamic array that grows by itself, so the rest of the program never has to
//   call new/delete for products.
//
// WHY A CLASS INSTEAD OF A PLAIN ARRAY IN main():
//   "Encapsulation" - the array, its count and its capacity can only change
//   through these functions, so they can never get out of sync. If stock numbers
//   ever look wrong, there is exactly ONE file to debug: Inventory.cpp.
//
// BEFORE YOU START: Product needs   int id;   int getId() const;   void setId(int)
//                   (add those to Product.h / Product.cpp first; default id = 0).

#ifndef INVENTORY_H
#define INVENTORY_H

#include "Product.h"

class Inventory
{
private:
    Product* items;   // points to the FIRST element of an array that lives on the heap
    int count;        // how many products are actually stored (always <= capacity)
    int capacity;     // how many products the array CAN hold before it must grow
    int nextId;       // ID the next brand-new product gets (1, 2, 3 ...)
                      // WHY: the program hands out IDs, not the user, so two
                      //      products can never accidentally share one.

    // ---------------- PRIVATE HELPERS (only Inventory can call these) ----------------

    // Grow the array to DOUBLE its size when it is full.
    // WHY DOUBLE and not +1?  Growing by 1 means adding n products copies the
    //   whole array n times -> about n*n/2 copies (O(n^2), slow).
    //   Doubling copies rarely, so each add costs O(1) on average ("amortised").
    //   This is exactly how std::vector works inside - you're building a mini vector.
    void resize();

    // Return the INDEX (0..count-1) of the product with this id, or -1 if not found.
    // WHY: both findById versions, receiveStock and removeStock all need
    //      "search by id". Writing the loop ONCE means one place to debug
    //      (the DRY rule: Don't Repeat Yourself).
    // SPEED: linear search, O(n). With ~50-200 products that's microseconds, so a
    //        hash map isn't worth the extra complexity.
    int indexOf(int id) const;

public:
    // Constructor: start with room for initialCapacity products (at least 1).
    Inventory(int initialCapacity = 4);

    // =========================== RULE OF FIVE ===========================
    // C++ copies objects automatically (pass by value, a = b, return x).
    // The automatic copy only copies the POINTER 'items', not the array it points to.
    // Two Inventories would then share one array, and when both destructors run,
    // delete[] happens TWICE -> crash. These 5 functions prevent that.
    // (Class teaches the Rule of THREE = #1-#3. #4-#5 are the C++11 "move" upgrade.)

    // #1 Destructor - runs automatically when an Inventory goes out of scope.
    //    Gives the heap memory back. Without it = memory leak.
    ~Inventory();

    // #2 Copy constructor - used for:  Inventory b = a;  or passing by value.
    //    DEEP copy: a brand-new array holding copies of every product.
    Inventory(const Inventory& other);

    // #3 Copy assignment - used for:  b = a;  when b already exists.
    //    b already owns an array, so it must free that one AND deep-copy a's.
    Inventory& operator=(const Inventory& other);

    // #4 Move constructor - used when the source is about to be thrown away
    //    (e.g.  return temp;  or  Inventory b = std::move(a); ).
    //    Instead of copying every product we STEAL the pointer: O(1) instead of O(n).
    //    'noexcept' = promise it can't throw; std::vector only uses moves that promise this.
    Inventory(Inventory&& other) noexcept;

    // #5 Move assignment - same idea for:  b = std::move(a);
    //    Storage.cpp uses it so loading a save file doesn't copy everything twice.
    Inventory& operator=(Inventory&& other) noexcept;

    // =========================== CORE OPERATIONS ===========================

    // Add a product. Returns its ID on success, or -1 on failure.
    //   - p.getId() == 0 -> brand new: give it nextId, then nextId++.
    //   - p.getId() >  0 -> loaded from the save file: keep that ID; return -1 if
    //                       it's already used; make sure nextId stays > every ID.
    // WHY take Product BY VALUE: we need our own copy anyway (to set the id), and
    //   the caller can std::move() into it to skip a copy.
    // WHY return the ID: the website needs to know which ID the new product got.
    int addProduct(Product p);

    // Find a product by ID -> pointer to it, or nullptr if not found.
    // !!! DANGLING POINTER RULE !!!
    //   The pointer points INSIDE the items array. The next addProduct() may call
    //   resize(), which delete[]s that array -> the old pointer now points at freed
    //   memory and using it crashes at random (the worst kind of bug).
    //   So: use the pointer right away, NEVER store it. Machines/pull-sheets store
    //   the product's ID (an int) and look it up again when they need it.
    Product* findById(int id);              // lets you modify the product
    const Product* findById(int id) const;  // read-only, used by const code
                                            // (the pull-sheet must never change stock)

    // Add units (Sam's Club run). False if id doesn't exist or amount <= 0.
    bool receiveStock(int id, int amount);

    // Remove units (loading the truck). False if id doesn't exist, amount <= 0,
    // or amount > current stock -> stock can never go negative.
    bool removeStock(int id, int amount);

    //remove product from inventory
    bool removeProduct(int id);

    // Getters so other code can loop over products without touching the array:
    //   for (int i = 0; i < inv.getCount(); i++) { const Product& p = inv.getAt(i); }
    int getCount() const;
    int getCapacity() const;
    const Product& getAt(int index) const;   // index must be 0..count-1
    void printInventory() const;              // prints all products in a table
    
};

#endif
