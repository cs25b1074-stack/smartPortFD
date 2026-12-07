# SmartPortFD: Smart Port Simulator

A console-based **smart port simulator** written in C++, built as a team project for
**25CS2001 Object Oriented Programming** at **IIITDM Kancheepuram**.

The user sets up a port with berths and cranes, adds cargo containers bound for different
destinations, and then runs a step-by-step simulation in which ships dock, cranes load
containers, and ships depart. The project is deliberately small and readable: its main purpose
is to show core OOP concepts working together in one program.

---

## Team

| Name | Roll number | Main area |
|---|---|---|
| S Tanish | CS25B1009 | `Port`, `DynArray` template, `main.cpp` menu and binding demo |
| S Ritu Krithik | CS25B1033 | `Crane` hierarchy and `Berth` |
| Dharmik Sankabalan Balamurugan | CS25B1055 | `Container` hierarchy |
| Mithunn Balaji Sivakumar | CS25B1074 | `Ship` |

---

## Features

- **Port setup**: create 1 to 5 berths, each with a length, water depth and its own crane
  (Gantry or Mobile) with a maximum lift.
- **Containers**: add up to 15 containers of three types (Hazardous, Reefer, Standard), each with
  a weight (0.1 to 35 t) and one of 15 world destinations.
- **Automatic ship creation**: the first container for a destination creates a ship for it; later
  containers for the same destination join that ship until it is full.
- **Simulation**: run one step at a time or straight to the end. Each step, docked ships are
  loaded and depart, and waiting ships dock at a free berth that is long and deep enough.
- **Realistic lifting rules**: each container type needs a different safety margin, and a Mobile
  crane may only use 80% of its rated lift, so some containers end up marked *Too heavy*.
- **Port status view**: berths, ships and every container with its current status.
- **OOP demo (menu option 6)**: shows static and dynamic binding side by side.
- **Robust input**: non-numeric input is rejected and re-asked; end of input closes the program
  cleanly instead of looping forever.

---

## OOP concepts and where to find them

| Concept | Where it is shown |
|---|---|
| **Classes and encapsulation** | Every class keeps its data `private`/`protected` and exposes getters and checked setters (`ship.h`, `berth.h`, `container.h`). |
| **Constructors with validation** | `Container`, `Crane`, `Berth` and `Ship` constructors reject out-of-range values. |
| **Static members** | `nextID` counters in `Container`, `Berth` and `Ship` give every object a unique ID; `Container::places[]` and `Container::getPlaceName()` are shared by all containers. |
| **Inheritance** | `HazardousContainer`, `ReeferContainer`, `StandardContainer` derive from `Container`; `GantryCrane`, `MobileCrane` derive from `Crane`; all exception classes derive from `PortException`, which derives from `std::exception`. |
| **Abstract classes / pure virtual functions** | `Container` (`clone()`, `requiredLift()`) and `Crane` (`clone()`, `getTypeName()`) cannot be instantiated. |
| **Runtime polymorphism (dynamic binding)** | `Port::step()` works only with `Container&` and `Crane&`, yet calls the right `requiredLift()` (x1.5, x1.1 or x1.0) and `canLift()` (full or 80% rating) for the real object. |
| **Static binding** | `showLabel()` is deliberately **non-virtual**; menu option 6 calls it through a base pointer and on the object to show the difference. |
| **Virtual destructors** | `Container` and `Crane` have virtual destructors so derived objects are freed correctly through base pointers. |
| **Factory method** | `Container::create(type, weight, destination)` picks the concrete class at run time. |
| **Virtual constructor (`clone()`)** | Ships and berths copy containers and cranes through `clone()` without knowing their real type. |
| **Composition** | A `Berth` owns its `Crane`; a `Ship` owns its cargo of containers; a `Port` owns its berths and ships. |
| **Rule of Three / deep copy** | `Berth` and `Ship` define a copy constructor, `operator=` (with self-assignment check) and a destructor. `DynArray` forbids copying by declaring those private. |
| **Operator overloading** | `Ship::operator+=` adds a container to a ship; `DynArray::operator[]` gives bounds-checked indexing. |
| **Class template** | `DynArray<T>` (`dynarray.h`) is one growable array used as both `DynArray<Berth>` and `DynArray<Ship>` inside `Port`. |
| **Function template** | `readValue<T>()` in `main.cpp` reads and range-checks both `int` and `double` input. |
| **Exception handling** | Custom hierarchy in `exceptions.h` (`InvalidValueException`, `CapacityException`, `NotFoundException`, `InputException`); thrown by constructors and lookups, caught by `const` reference from most to least specific in `main.cpp`; `DynArray::add` cleans up and rethrows. |

---

## Classes and files

| File | Contents |
|---|---|
| `exceptions.h` | `PortException` base class and its four derived exception types. |
| `container.h` / `container.cpp` | Abstract `Container` and its three derived types, the destination list, ID counter and factory. |
| `crane.h` / `crane.cpp` | Abstract `Crane`, `GantryCrane` (full lift) and `MobileCrane` (80% of rated lift). |
| `berth.h` / `berth.cpp` | `Berth`: size, depth, owned crane, docking and release. |
| `ship.h` / `ship.cpp` | `Ship`: size, destination, capacity and a dynamic array of owned containers. |
| `dynarray.h` | `DynArray<T>` class template (header only). |
| `port.h` / `port.cpp` | `Port`: holds berths and ships, runs each simulation step, prints status. |
| `main.cpp` | Menu, input helpers (`readValue<T>`, `readYesNo`), binding demo, top-level exception handling. |
| `step0_tests/` | Stand-alone test programs for containers/cranes, berths and the port. |

### How the pieces relate

```
Port
 ├── DynArray<Berth>  ── each Berth owns one Crane  (GantryCrane | MobileCrane)
 └── DynArray<Ship>   ── each Ship owns Container*  (Hazardous | Reefer | Standard)

PortException ── InvalidValueException | CapacityException | NotFoundException | InputException
```

### Lifting rules

| Container type | Lift needed |
|---|---|
| Hazardous | weight x 1.5 |
| Reefer | weight x 1.1 |
| Standard | weight x 1.0 |

A Gantry crane can lift up to its full rating; a Mobile crane only up to 80% of it.

---

## Build and run

Requires any C++ compiler (the code is plain C++98, no external libraries).

**Linux / macOS / Windows (recent g++):**

```bash
g++ *.cpp -o smartport
./smartport
```

**Windows with an older MinGW** (if the plain command fails), select the GNU C++98 dialect:

```bash
g++ -std=gnu++98 *.cpp -o smartport.exe
smartport.exe
```

`g++ *.cpp` only picks up files in the main folder, so the test programs (which have their own
`main()`) are never mixed into the build.

### Running the tests

From the project folder:

```bash
g++ -std=c++98 -Wall -Wextra container.cpp crane.cpp step0_tests/step0_test.cpp -o step0_test && ./step0_test
g++ -std=c++98 -Wall -Wextra berth.cpp crane.cpp step0_tests/berth_test.cpp -o berth_test && ./berth_test
g++ -std=c++98 -Wall -Wextra port.cpp berth.cpp crane.cpp ship.cpp container.cpp step0_tests/port_test.cpp -o port_test && ./port_test
```

Each program prints its checks and ends with a "passed" line.

---

## Using the simulator

```
MAIN MENU
  1) Set up the port
  2) Add containers
  3) View port status
  4) Run simulation
  5) Exit
  6) OOP demo: static vs dynamic binding
```

A typical session: **1** to create berths, **2** to add containers (ships are created as
needed), **3** to check the port, **4** to run the simulation, **6** at any time to see the
binding demo.

### Sample session (abridged)

Setup: Berth 1 is 100 m with a 25 t Gantry crane; Berth 2 is 200 m with a 10 t Mobile crane.
Four containers are added for New York and San Francisco. A third New York container is
rejected because that ship's capacity is 2.

```
Choose destination: Container not added: Ship is full.
...
--- PORT STATUS ---
Berth 1 -- 100 m long -- 10 m deep -- Gantry crane max 25 t -- Free
Berth 2 -- 200 m long -- 12 m deep -- Mobile crane max 10 t -- Free
Ship 1 (New York) -- 100 m -- needs 10 m depth -- 2 of 2 containers -- Waiting
    C1 -- Hazardous -- 20 t -- To: New York -- Waiting
    C2 -- Standard -- 20 t -- To: New York -- Waiting
Ship 2 (San Francisco) -- 150 m -- needs 10 m depth -- 2 of 3 containers -- Waiting
    C3 -- Reefer -- 8.5 t -- To: San Francisco -- Waiting
    C4 -- Standard -- 7.5 t -- To: San Francisco -- Waiting
Containers: 4 of 15
```

Option 6, the binding demo:

```
1) p->showLabel()       [non-virtual, through Container*]
   Container label: C5 -- Hazardous
2) p->displayDetails()  [virtual, through Container*]
   C5 -- Hazardous -- 10 t -- To: New York -- Waiting
    Hazardous cargo: needs special handling
3) h.showLabel()        [non-virtual, on the object itself]
   Hazardous container label: C5 -- handle with care
4) p->requiredLift()    [virtual] = 15 t (10 t x 1.5 safety factor)
```

Option 4, running the simulation to the end:

```
--- Step 1 ---
Ship 1 docked at Berth 1
Ship 2 docked at Berth 2

--- Step 2 ---
Berth 1: C1 (Hazardous, needs 30 t) is too heavy for the Gantry crane
Berth 1: Gantry crane loaded C2 (Standard, needs 20 t)
Ship 1 departed
Berth 2: C3 (Reefer, needs 9.35 t) is too heavy for the Mobile crane
Berth 2: Mobile crane loaded C4 (Standard, needs 7.5 t)
Ship 2 departed

All ships have left. Simulation complete.
```

Both the same-weight pair (C1 vs C2) and the Reefer on the Mobile crane (9.35 t needed, but
only 8 t allowed from a 10 t rating) show polymorphism deciding the outcome.

---

## Project structure

```
smartPortFD/
├── main.cpp
├── port.h        port.cpp
├── ship.h        ship.cpp
├── berth.h       berth.cpp
├── crane.h       crane.cpp
├── container.h   container.cpp
├── dynarray.h
├── exceptions.h
├── REVIEW_GUIDE.md
└── step0_tests/
    ├── step0_test.cpp
    ├── berth_test.cpp
    └── port_test.cpp
```

---

## Design notes

- The code intentionally uses C++98 with raw arrays and `char[]` strings (no STL containers or
  `std::string`) so that memory ownership, deep copying and the Rule of Three are written out and
  visible, as covered in the course.
- Containers are all standard 20-foot units; only type, weight and destination vary.
- The port holds at most 15 containers and 5 berths to keep sessions short and readable.
