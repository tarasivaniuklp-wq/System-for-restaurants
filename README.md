# Restaurant Cloud System

A C++20 console application that models core restaurant workflows: customer registration and login, menu management, order creation, staff management, ingredient inventory, and persistent storage backed by PostgreSQL.

The project uses object-oriented design and separates domain models, business logic, user interaction, and data access.

## Features

- **User accounts and roles** — registration and login for customers, VIP customers, and administrators.
- **Role-based workflows** — customer ordering flows and an administrator panel.
- **Menu management** — create dishes and drinks, organize items by category, and remove menu entries.
- **Order processing** — build orders, calculate totals, and check ingredient availability.
- **Inventory management** — maintain ingredient quantities and reduce stock when items are ordered.
- **Staff management** — manage waiters and cooks, including roles and salaries.
- **Pricing strategies** — separate pricing policies for regular customers, VIP customers, and staff.
- **Menu decorators** — customize items with add-ons such as extra sauce or a double portion.
- **Persistence** — storage abstraction with a PostgreSQL implementation; SQLite amalgamation sources are also included.
- **Dependency injection** — application dependencies are assembled at startup using Boost.DI.

## Architecture

| Component | Responsibility |
|---|---|
| `Models.hpp` | Domain entities and interfaces, including users, staff, menu items, dishes, and drinks |
| `Systems.hpp` | Restaurant operations, users, orders, pricing workflows, and inventory logic |
| `Storage.hpp` | Storage abstraction and database-backed persistence |
| `Controler.hpp` | Application controller, authentication, customer flow, and administrator flow |
| `UI.hpp` | Console menus and input/output |
| `Utils.hpp` | Shared validation and message utilities |
| `main.cpp` | Application entry point and dependency-injection setup |

## Technology Stack

- **Language:** C++20
- **Build system:** CMake
- **Database:** PostgreSQL
- **PostgreSQL client:** libpqxx
- **JSON:** nlohmann/json
- **Dependency injection:** Boost.DI
- **Embedded database source:** SQLite amalgamation

## Repository Layout

```text
System-for-restaurants/
├── include/
│   ├── Controler.hpp
│   ├── Models.hpp
│   ├── Storage.hpp
│   ├── Systems.hpp
│   ├── UI.hpp
│   ├── Utils.hpp
│   ├── di.hpp
│   ├── json.hpp
│   └── sqlite-amalgamation-*/
├── CMakeLists.txt
├── UML_diagram.svg
├── main.cpp
├── tests.cpp
├── .env.example
└── README.md
```

## Build

### Prerequisites

- CMake 3.16 or newer
- A C and C++ compiler with C++20 support
- [vcpkg](https://github.com/microsoft/vcpkg)
- libpqxx installed through vcpkg

Install libpqxx for a 64-bit Windows triplet (from your vcpkg directory):

```powershell
.\vcpkg.exe install libpqxx:x64-windows
```

### Configure and build on Windows (PowerShell)

Set `VCPKG_ROOT` to your local vcpkg directory. For example:

```powershell
$env:VCPKG_ROOT = "D:\\path\\to\\vcpkg"
cmake -S . -B build
cmake --build build --config Release
```

The CMake configuration automatically uses the vcpkg toolchain when `VCPKG_ROOT` is set. You can also pass the toolchain explicitly:

```powershell
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"
```

### Run tests

```powershell
ctest --test-dir build -C Release --output-on-failure
```

The test executable is built from `tests.cpp`.

## Database Configuration and Security

The application reads its PostgreSQL connection string from the `DATABASE_URL` environment variable. The expected format is libpqxx/libpq keyword-value connection syntax, for example:

```text
host=YOUR_NEON_HOST user=YOUR_USER password=YOUR_PASSWORD dbname=YOUR_DATABASE sslmode=require
```

Copy `.env.example` as a starting template if useful, but note that the C++ application does not automatically load `.env` files. Set `DATABASE_URL` in your shell or IDE run configuration before launching the application.

**Never commit database URLs, usernames, passwords, API keys, or other credentials.** Use environment variables or a secrets manager. A secret removed from Git history may still be valid at its provider, so revoke or rotate credentials that were exposed.

## UML

The repository includes [UML_diagram.svg](./UML_diagram.svg), which provides a visual overview of the system design.

## Project Focus

This project demonstrates practical C++ object-oriented programming, separation of concerns, domain modeling, dependency injection, data persistence, and a small restaurant-management workflow.
