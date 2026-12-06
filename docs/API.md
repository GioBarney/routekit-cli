# RouteKit HTTP API

`src/server.cpp` (C++) and `web/index.html` (JavaScript) must use these exact
paths and field names. Change this file FIRST if you change the API.

**Errors:** every failed request returns `{ "error": "message" }` with a status code:
`400` bad input · `404` id not found · `409` duplicate · `500` save failed.
The page shows `error` to the user.

## Inventory

### `GET /api/inventory`
```json
[
  { "id": 1, "name": "Doritos Nacho Cheese", "category": "Snacks",
    "stock": 36, "unitsPerCase": 12, "cases": 3, "singles": 0,
    "reorderLevel": 12, "isLowStock": false, "cost": 0.65, "price": 1.50 }
]
```
`cases`, `singles` and `isLowStock` (= `stock <= reorderLevel`) are calculated by C++,
so the business rules live in one place, not copied into JavaScript.

### `POST /api/inventory`  - add a product
Request (no `id` - **the server assigns it**, so IDs can never collide):
```json
{ "name": "Snickers", "category": "Candy", "stock": 24,
  "unitsPerCase": 24, "reorderLevel": 10, "cost": 0.80, "price": 1.75 }
```
Response `201`: the full product object, including its new `id`.

### `POST /api/inventory/:id/receive`
Request `{ "amount": 24 }` (must be > 0). Response: the updated product.

## Machines

### `GET /api/machines`
Sorted by `priority`, highest first.
```json
[
  { "id": 101, "type": "Snack", "location": "Hospital Breakroom",
    "priority": 14.0, "totalDeficit": 14,
    "slots": [ { "slotCode": "A1", "productId": 1, "capacity": 20,
                 "currentQty": 6, "deficit": 14 } ] }
]
```

### `POST /api/machines/:id/slot`
Request `{ "slotCode": "A1", "currentQty": 18 }` (0..capacity). Response: the updated machine.

## Pull-sheet

### `GET /api/pullsheet?machines=101,102`
`machines` is optional; leave it out for every machine. Read-only: never changes stock.
Sorted by biggest shortage first.
```json
[
  { "productId": 1, "productName": "Doritos Nacho Cheese",
    "totalNeeded": 30, "packable": 24, "shortage": 6,
    "cases": 2, "singles": 0, "machineIds": [101, 102] }
]
```
