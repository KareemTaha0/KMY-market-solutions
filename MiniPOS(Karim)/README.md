# K Market Yalla

C++17 / Qt 6 desktop point-of-sale app with SQLite storage.

## Build
```
cmake -S . -B build
cmake --build build
./build/MiniPOS          # or run from Qt Creator
ctest --test-dir build   # unit tests
```
Requires Qt 6.4+ with the Widgets, Sql (SQLite driver) and Test modules.

## Demo accounts
| User    | Password    | Role    | Access                         |
|---------|-------------|---------|--------------------------------|
| manager | manager123  | Manager | Checkout, Inventory, Reports, discounts |
| cashier | cashier123  | Cashier | Checkout only                  |

## Layout
- `src/models` - Money, Product, Cart (table model + totals), Receipt, sale structs
- `src/db`     - Database (all SQL)
- `src/ui`     - Login, MainWindow, Checkout/Inventory/Reports pages, dialogs
- `tests`      - Qt Test unit tests
