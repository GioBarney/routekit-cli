# Test Plan - RouteKit CLI

One row per test. Fill in "Actual" and "Pass?" after running it.

## Feature 1 - Warehouse Inventory (`Product` + `Inventory`)

| # | What I'm testing | Input | Expected result | Actual | Pass? |
|---|------------------|-------|-----------------|--------|-------|
| 1 | Auto-assign IDs and dynamic array growth (`resize`) | Create `Inventory(2)`, add 5 products with `id = 0` | All 5 added with IDs 1..5; `getCount() == 5`; capacity grows without data loss | | |
| 2 | Lookup after resize (`findById`) | `findById(1)` after array has resized | Returns valid pointer to first product (not `nullptr`) | | |
| 3 | Deep copy (Rule of Five) | Copy `Inventory b = a;`, call `b.receiveStock(1, 50)` | `b`'s stock increases by 50; `a`'s stock is unchanged (no shared heap pointer) | | |
| 4 | Stock validation (`removeStock`) | `removeStock(1, 999)` where stock is 10 | Returns `false`; stock remains 10 (never negative) | | |

## Feature 2 - Vending Machine Hierarchy (`Machine`, `SnackMachine`, `DrinkMachine`)

| # | What I'm testing | Input | Expected result | Actual | Pass? |
|---|------------------|-------|-----------------|--------|-------|
| 5 | Slot validation (`addSlot`) | `currentQty > capacity` (e.g., cap 6, qty 10) or duplicate slot code | Returns `false`; invalid slot is rejected | | |
| 6 | Deficit calculation (`Slot::deficit`, `totalDeficit`) | Slot with capacity 12, currentQty 4 | `deficit() == 8`; `totalDeficit()` sums all active slots | | |
| 7 | Polymorphism (`typeName`, `restockPriority`) | `SnackMachine` and `DrinkMachine` stored in `vector<unique_ptr<Machine>>` | Calling `m->typeName()` returns `"Snack"` / `"Drink"` and `restockPriority()` uses each subclass's formula | | |

## Feature 3 - Truck Pull-Sheet (`generatePullSheet`)

| # | What I'm testing | Input | Expected result | Actual | Pass? |
|---|------------------|-------|-----------------|--------|-------|
| 8 | Cross-machine aggregation & shortage | Two machines both need the same product (total deficit > warehouse stock) | Combined into ONE `PullItem`; `packable == stock`, `shortage == totalNeeded - stock` (no double-counting) | | |
| 9 | Case/single breakdown | Product with `unitsPerCase = 24`, `packable = 25` | `cases == 1`, `singles == 1` | | |
| 10 | Shortage sorting | Mix of items with shortages and items with 0 shortage | Highest `shortage` appears first; ties sorted alphabetically by `productName` | | |
| 11 | Unknown product guard | Slot pointing to non-existent product ID (e.g., `999`) | Included in pull-sheet as `"UNKNOWN PRODUCT #999"` with `shortage == totalNeeded` | | |

## Edge cases to cover

- Empty lists (no machines, no products yet)
- Bad input (letters where a number goes, negative numbers, 0)
- Array growth (adding more items than initial capacity, and adding after a `std::move`)
- `unitsPerCase == 0` guard in `generatePullSheet` (avoids divide-by-zero)
- Memory: every `new[]` in `Inventory` has a matching `delete[]` in `~Inventory()` / `resize()`
