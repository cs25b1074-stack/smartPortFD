// Tanish's Port test. NOT part of the project build: it lives in its own folder so
// `g++ *.cpp` never sees this second main().
// Build (from the project folder): g++ -std=c++98 -Wall -Wextra port.cpp berth.cpp crane.cpp ship.cpp container.cpp step0_tests/port_test.cpp -o port_test
#include "../port.h"
#include "../exceptions.h"
#include "../dynarray.h"
#include <iostream>
#include <cstring>
using namespace std;

static int failures = 0;

static void check(bool ok, const char *name)
{
  if (ok)
  {
    cout << "PASS: " << name << endl;
  }
  else
  {
    cout << "FAIL: " << name << endl;
    failures++;
  }
}

static bool statusIs(Container &c, const char *s)
{
  return strcmp(c.getStatus(), s) == 0;
}

// One berth with the given crane, and one empty ship for New York.
// The tests then run Port::step(), which only sees Container& and Crane& (dynamic binding).
static void makePort(Port &port, double lift, int craneType)
{
  port.setupBerths(1);
  port.setBerth(0, Berth(100, 10, lift, craneType));
  port.addShip(Ship(100, 10, 1, 5));
}

int main()
{
  // 1. 20 t Hazardous needs 30 t: a 25 t gantry refuses it, the same weight as Standard loads.
  {
    Port port;
    makePort(port, 25, 1);
    port.getShip(0) += HazardousContainer(20, 1);
    port.getShip(0) += StandardContainer(20, 1);
    while (!port.isFinished())
    {
      port.step();
    }
    check(statusIs(port.getShip(0).getContainer(0), "Too heavy"), "Port: 20 t Hazardous is too heavy for a 25 t gantry");
    check(statusIs(port.getShip(0).getContainer(1), "Loaded"), "Port: 20 t Standard loads on a 25 t gantry");
  }

  // 2. A 10 t Mobile crane only allows 8 t, so an 8.5 t Standard is refused.
  {
    Port port;
    makePort(port, 10, 2);
    port.getShip(0) += StandardContainer(8.5, 1);
    port.getShip(0) += StandardContainer(7.5, 1);
    while (!port.isFinished())
    {
      port.step();
    }
    check(statusIs(port.getShip(0).getContainer(0), "Too heavy"), "Port: 10 t Mobile crane refuses 8.5 t Standard");
    check(statusIs(port.getShip(0).getContainer(1), "Loaded"), "Port: 10 t Mobile crane loads 7.5 t Standard");
  }

  // 3. addShip copies every ship into a bigger array: a Reefer must stay a Reefer (clone()).
  {
    Port port;
    port.addShip(Ship(100, 10, 2, 3));
    port.getShip(0) += ReeferContainer(10, 2);
    port.addShip(Ship(100, 10, 3, 3)); // grows the array, copies ship 0
    Container &c = port.getShip(0).getContainer(0);
    check(strcmp(c.getType(), "Reefer") == 0, "Port: Reefer survives addShip growing the array");
    check(c.requiredLift() > 10.9 && c.requiredLift() < 11.1, "Port: copied Reefer still needs weight x 1.1");
  }

  // 4. Bad values throw and can be caught by reference.
  {
    bool caught = false;
    try
    {
      Container *c = Container::create(4, 10, 1);
      delete c;
    }
    catch (const InvalidValueException &)
    {
      caught = true;
    }
    check(caught, "Container::create(4, 10, 1) throws InvalidValueException");

    caught = false;
    try
    {
      StandardContainer s(36, 1);
    }
    catch (const PortException &) // base class catches a derived exception
    {
      caught = true;
    }
    check(caught, "36 t container throws, caught as PortException");

    Port port;
    port.setupBerths(1);
    caught = false;
    try
    {
      port.setBerth(5, Berth(100, 10, 20, 1));
    }
    catch (const NotFoundException &)
    {
      caught = true;
    }
    check(caught, "setBerth with a bad index throws NotFoundException");

    caught = false;
    try
    {
      port.getShip(0);
    }
    catch (const NotFoundException &)
    {
      caught = true;
    }
    check(caught, "getShip with a bad index throws NotFoundException");
  }

  // 5. A full ship refuses another container.
  {
    Port port;
    port.addShip(Ship(100, 10, 1, 1));
    Ship &ship = port.getShip(0);
    ship += StandardContainer(5, 1);
    bool refused = false;
    try
    {
      ship += StandardContainer(5, 1);
      refused = (ship.getCount() == 1); // Ship's += may refuse quietly instead of throwing
    }
    catch (const CapacityException &)
    {
      refused = true;
    }
    check(refused && ship.isFull(), "A full ship refuses another container");
  }

  // 6. The DynArray class template works for any type, and [] checks the index.
  {
    DynArray<int> numbers; // the same template as Port's DynArray<Ship>, now for int
    numbers.add(4);
    numbers.add(7);
    check(numbers.size() == 2 && numbers[0] == 4 && numbers[1] == 7, "DynArray<int> stores and grows");

    bool caught = false;
    try
    {
      numbers[2];
    }
    catch (const NotFoundException &)
    {
      caught = true;
    }
    check(caught, "DynArray [] with a bad index throws NotFoundException");

    DynArray<Ship> ships;
    ships.add(Ship(100, 10, 4, 2));
    ships[0] += HazardousContainer(5, 4);
    ships.add(Ship(100, 10, 5, 2)); // grows: ship 0 is deep-copied
    check(strcmp(ships[0].getContainer(0).getType(), "Hazardous") == 0, "DynArray<Ship> keeps cargo types when it grows");
  }

  if (failures == 0)
  {
    cout << "\nAll Port tests passed." << endl;
    return 0;
  }
  cout << "\n" << failures << " Port test(s) failed." << endl;
  return 1;
}
