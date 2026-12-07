// Ritu's berth test. NOT part of the project build: it lives in its own folder so
// `g++ *.cpp` never sees this second main().
// Build: g++ -std=c++98 -Wall -Wextra berth.cpp crane.cpp step0_tests/berth_test.cpp -o berth_test
#include "../berth.h"
#include "../crane.h"
#include "../exceptions.h"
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

// getCrane() is non-const in the project interface, so this takes Berth by reference.
static bool isType(Berth &b, const char *name)
{
  try
  {
    return strcmp(b.getCrane().getTypeName(), name) == 0;
  }
  catch (const PortException &)
  {
    return false;
  }
}

int main()
{
  // 1. Copy constructor keeps the real crane type (no slicing).
  {
    Berth mobile(100, 10, 10, 2);
    Berth copy(mobile);
    check(isType(copy, "Mobile"), "copy constructor keeps the Mobile crane");
    check(copy.getCrane().getMaxLift() == 10.0, "copy constructor keeps the 10 t rating");
  }

  // 2. operator= keeps the real crane type, replacing a different old crane.
  {
    Berth mobile(100, 10, 10, 2);
    Berth other(120, 12, 40, 1); // Gantry 40 t
    other = mobile;
    check(isType(other, "Mobile"), "operator= keeps the Mobile crane");
    check(other.getCrane().getMaxLift() == 10.0, "operator= copies the 10 t rating");
    check(other.canFit(100, 10) && !other.canFit(100, 11), "operator= copies length and depth");
  }

  // 3. Deep copy: the original is destroyed, the copy still owns a working crane.
  {
    Berth copy(100, 10, 10, 1); // will be overwritten below
    {
      Berth mobile(100, 10, 10, 2);
      copy = mobile;
    } // mobile destroyed here: its crane is deleted
    check(isType(copy, "Mobile"), "copy outlives the original (deep copy)");
    check(!copy.getCrane().canLift(8.5), "copied 10 t Mobile crane still has the 80% limit");
  }

  // 4. Self-assignment is safe.
  {
    Berth b(100, 10, 10, 2);
    b = b;
    check(isType(b, "Mobile"), "self-assignment keeps the Mobile crane");
    check(b.getCrane().getMaxLift() == 10.0, "self-assignment keeps the rating intact");
  }

  // 5. Default berth has no crane: getCrane() throws, displayDetails() does not crash.
  {
    Berth empty;
    bool thrown = false;
    try
    {
      empty.getCrane();
    }
    catch (const NotFoundException &e)
    {
      thrown = true;
      cout << "  caught: " << e.what() << endl;
    }
    check(thrown, "default Berth getCrane() throws NotFoundException");
    cout << "  default berth display: ";
    empty.displayDetails();
  }

  // 6. Bad values throw InvalidValueException, and a failed constructor takes no ID.
  {
    Berth good(100, 10, 10, 1);
    int idBefore = good.getBerthID();
    int thrownCount = 0;

    try
    {
      Berth badLength(10, 10, 10, 1);
      (void)badLength;
    }
    catch (const InvalidValueException &e)
    {
      thrownCount++;
      cout << "  caught: " << e.what() << endl;
    }
    try
    {
      Berth badDepth(100, 1, 10, 1);
      (void)badDepth;
    }
    catch (const InvalidValueException &e)
    {
      thrownCount++;
      cout << "  caught: " << e.what() << endl;
    }
    try
    {
      Berth badLift(100, 10, 150, 1);
      (void)badLift;
    }
    catch (const InvalidValueException &e)
    {
      thrownCount++;
      cout << "  caught: " << e.what() << endl;
    }
    try
    {
      Berth badType(100, 10, 10, 3);
      (void)badType;
    }
    catch (const InvalidValueException &e)
    {
      thrownCount++;
      cout << "  caught: " << e.what() << endl;
    }
    check(thrownCount == 4, "bad length, depth, lift and craneType all throw InvalidValueException");

    Berth next(100, 10, 10, 1);
    check(next.getBerthID() == idBefore + 1, "failed constructors take no berth ID");
  }

  // 7. A 10 t Mobile berth refuses 8.5 t but accepts 8.0 t.
  {
    Berth mobile(100, 10, 10, 2);
    check(!mobile.getCrane().canLift(8.5), "10 t Mobile berth refuses 8.5 t");
    check(mobile.getCrane().canLift(8.0), "10 t Mobile berth accepts 8.0 t");

    Berth gantry(100, 10, 10, 1);
    check(gantry.getCrane().canLift(8.5), "10 t Gantry berth accepts 8.5 t");
    cout << "  gantry berth display: ";
    gantry.displayDetails();
  }

  cout << (failures == 0 ? "ALL CHECKS PASSED" : "SOME CHECKS FAILED") << endl;
  return failures == 0 ? 0 : 1;
}
