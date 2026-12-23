<div align="center">

<img src="icon.png" alt="K Market Yalla icon" width="140">

# K Market Yalla (KMY)

**A supermarket point-of-sale desktop app: checkout, inventory and reports in one place.**

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![Qt 6](https://img.shields.io/badge/Qt-6.4%2B-41CD52?logo=qt&logoColor=white)
![SQLite](https://img.shields.io/badge/SQLite-database-003B57?logo=sqlite&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-3.19%2B-064F8C?logo=cmake&logoColor=white)

[Features](#features) • [Quick start](#quick-start) • [Demo accounts](#demo-accounts) • [Structure](#project-structure) • [Team](#team)

</div>

---

## Features

| Checkout | Inventory | Reports |
|---|---|---|
| Barcode scan or name search | Add, edit and delete products | Sales report with chart |
| Live stock checks | Product categories | Best sellers |
| Cash (with change) or simulated card | Low-stock thresholds | Checkout queue simulation |
| Line discounts and 14% VAT | Manager access only | Double-click a sale to open its receipt |

## Quick start

**Requirements:** a C++17 compiler, CMake 3.19+, and Qt 6.4+ (Widgets, Sql with the SQLite driver, and Test for the tests).

```bash
git clone https://github.com/KareemTaha0/KMY-market-solutions.git
cd KMY-market-solutions
cmake -S . -B build
cmake --build build
./build/KMYMarket
```

> With multi-config generators such as Visual Studio, the executable is in `build/Debug/`.

## Demo accounts

| User | Password | Role | Access |
|---|---|---|---|
| `manager` | `manager123` | Manager | Checkout, Inventory, Reports, discounts |
| `cashier` | `cashier123` | Cashier | Checkout only, no discounts |

> These are for demo use only. Passwords are salted SHA-256; a real deployment should use a slow hash such as Argon2, bcrypt or PBKDF2.

## Good to know

- Discounts are per cart line (percent or fixed EGP) and applied before VAT.
- Card payments are simulated; only the last 4 digits are stored.
- Sales totals in Reports include VAT, while best-seller revenue is before VAT.
- Data is saved in `minipos.db` inside your user data folder.

## Tests

```bash
ctest --test-dir build
```

On a headless Linux machine, prefix it with `QT_QPA_PLATFORM=offscreen`. The tests cover the cart, database (including migration), reports and a full sale through the GUI.

## Project structure

```text
├── src/
│   ├── models/    # Money, Product, Cart, Receipt, Sale
│   ├── db/        # SQLite layer (all SQL lives here)
│   ├── reports/   # Report calculations, no SQL
│   ├── ui/        # Login, Checkout, Inventory, Reports
│   └── main.cpp
├── tests/         # Qt Test suites
├── assets/        # Logos and icons
└── CMakeLists.txt
```

## Team

| Name | GitHub |
|---|---|
| Karim Taha | [@KareemTaha0](https://github.com/KareemTaha0) |
| Mahmoud Ayman | [@mahmoudaymanhh123-star](https://github.com/mahmoudaymanhh123-star) |
| Yassin Mohammed | [@yassinahmed107](https://github.com/yassinahmed107) |
| Marwan Mohammed | [@marwanmohamed999-coder](https://github.com/marwanmohamed999-coder) |

<div align="center">

Built with Agile/Scrum at **Obour University for Science and Technology**

</div>
