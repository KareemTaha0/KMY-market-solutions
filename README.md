# KMY Market (K Market Yalla)

C++17 / Qt 6 supermarket point-of-sale with SQLite storage. One app, three tabs:

| Tab | Comes from | Notes |
|-----|-----------|-------|
| Checkout | Marwan's checkout UI (`src/ui/CheckoutPage.ui`) | Now backed by the database: real products, stock checks, saved sales, receipts. Barcode scan **or** name search. |
| Inventory | Karim's MiniPOS | Managers only. Products now have a **category**. |
| Reports | KMY reports (`src/ui/ReportsPage.*`, `src/reports/`) | Sales report + chart, best sellers, queue simulation. Fed from the database. Double-click a sale to open its receipt. |

Login, roles, the database layer and the unit tests are Karim's MiniPOS.

## Build
```
cmake -S . -B build
cmake --build build
./build/KMYMarket
QT_QPA_PLATFORM=offscreen ctest --test-dir build   # tests (offscreen only needed on a headless machine)
```
Requires Qt 6.4+ with Widgets, Sql (SQLite driver) and Test.

## Demo accounts
| User    | Password    | Role    | Access |
|---------|-------------|---------|--------|
| manager | manager123  | Manager | Checkout, Inventory, Reports, discounts |
| cashier | cashier123  | Cashier | Checkout only (no discounts) |

## Behaviour worth knowing
- **Discounts** are per cart line (percent or fixed EGP, Marwan's design) and manager-only (Karim's rule). They are applied before 14% VAT and saved with each sale line.
- **Payment** is the in-page screen (cash with change / simulated card with last 4 digits). The card method is stored as `Card ****1234`.
- **Existing MiniPOS databases** open fine: `category` and `sale_items.discount_cents` are added automatically; old products get category `General`.
- Sales totals in Reports include VAT; best-seller revenue is before VAT (same as MiniPOS' top sellers).

## Layout
- `src/models` Money, Product, Cart (incl. line discounts), Receipt, sale structs
- `src/db` Database (all SQL, incl. report feeds)
- `src/reports` ReportsLogic (pure maths, no SQL)
- `src/ui` Login, MainWindow, Checkout / Inventory / Reports pages, dialogs
- `tests` cart, database (incl. migration), reports, and a headless GUI test of a full sale
