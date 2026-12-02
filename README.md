# Restaurant Cloud System

A C++20 console application that models the core workflows of a restaurant: customer registration and login, menu management, order creation, staff management, ingredient inventory, and persistent storage backed by PostgreSQL.

The project is built around object-oriented design and separates domain models, business logic, user interaction, and data access.

## Features

- **User accounts and roles** — registration and login flows for customers, VIP customers, and administrators.
- **Role-based workflows** — customer-facing menu and ordering flows, plus an administrator panel for restaurant operations.
- **Menu management** — create dishes and drinks, organize items by category, and remove menu entries.
- **Order processing** — build an order from menu items, calculate its total, and check ingredient availability.
- **Inventory management** — maintain ingredient quantities and reduce stock when menu items are ordered.
- **Staff management** — add waiters and cooks and keep track of staff roles and salaries.
- **Pricing strategies** — separate pricing policies for regular customers, VIP customers, and staff.
- **Menu decorators** — customize items with add-ons such as extra sauce or a double portion.
- **Persistence** — storage abstraction with a PostgreSQL implementation; the repository also includes SQLite amalgamation sources.
- **Dependency injection** — application dependencies are assembled at startup using Boost.DI.

## Architecture

The code is organized into several main components:

| Component | Responsibility |
|---|---|
| 'Models.hpp' | Domain entities and interfaces, including users, staff, menu items, dishes, and drinks |
| 'Systems.hpp' | Restaurant operations, users, orders, pricing-related workflows, and inventory logic |
| 'Storage.hpp' | Storage abstraction and database-backed persistence |
| 'Controler.hpp' | Application controller, authentication, customer flow, and administrator flow |
| 'UI.hpp' | Console menus and input/output |
| 'Utils.hpp' | Shared validation and message utilities |
| 'main.cpp' | Application entry point and dependency-injection setup |

The application entry point constructs the storage and domain services, injects them into the application, and starts the controller. The controller loads persisted data, runs the interactive menu loop, and saves data when the application exits through its normal flow.

## Technology Stack

- **Language:** C++20
- **Build system:** CMake
- **Database:** PostgreSQL
- **PostgreSQL client:** libpqxx
- **JSON:** nlohmann/json
- **Dependency injection:** Boost.DI
- **Embedded database source:** SQLite amalgamation (included in the repository)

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
└── tests.cpp
```

## Build

### Prerequisites

- A C++20-compatible compiler
- CMake 3.15 or newer
- vcpkg (or another way to provide the required native dependencies)
- libpqxx and its PostgreSQL client dependencies

The project currently uses a local vcpkg toolchain path in 'CMakeLists.txt'. Update 'CMAKE_TOOLCHAIN_FILE' to the path on your machine before configuring the project.

### Configure and build

From the repository root:

```bash
cmake -S . -B build
cmake --build build
```

The exact dependency setup and test target may need adjustment for your local environment; check 'CMakeLists.txt' before building. The current CMake file references a 'testing.cpp' source for the test executable, while the repository contains 'tests.cpp', so that target needs to be aligned before it can build successfully.

## Database Configuration and Security

The application connects to a PostgreSQL database. Configure the connection string through environment variables or a local, untracked configuration file before running the application.

**Never commit database URLs, usernames, passwords, API keys, or other credentials.** If a real database password has ever been committed to a public revision, treat it as exposed: rotate it at the database provider and remove the secret from the source code and repository history where appropriate. Use environment variables or a secrets manager instead of hard-coded credentials.

## UML

The repository includes [UML_diagram.svg](./UML_diagram.svg), which provides a visual overview of the system design.

## Project Focus

This project demonstrates practical C++ object-oriented programming, separation of concerns, domain modeling, dependency injection, data persistence, and the implementation of a small restaurant-management workflow.
