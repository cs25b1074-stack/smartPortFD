// Step 0 self-test. NOT part of the project build: it lives in its own folder so
// `g++ *.cpp` never sees this second main().
// Build: g++ -std=c++98 -Wall -Wextra container.cpp crane.cpp step0_tests/step0_test.cpp -o step0_test
#include "../container.h"
#include "../crane.h"
#include "../exceptions.h"
#include <iostream>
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

int main()
{
  // 1. 20 t Hazardous needs 30 t of lift; the same weight as Standard needs 20 t.
  {
    HazardousContainer h(20, 1);
    StandardContainer s(20, 1);
    check(h.requiredLift() == 30.0, "20 t Hazardous requires 30 t lift");
    check(s.requiredLift() == 20.0, "20 t Standard requires 20 t lift");

    GantryCrane c25(25);
    check(!c25.canLift(h.requiredLift()), "25 t gantry refuses the 30 t hazardous lift");
    check(c25.canLift(s.requiredLift()), "25 t gantry lifts the 20 t standard load");
  }

  // 2. Mobile crane rated 10 t refuses 8.5 t (limit is 8 t).
  {
    MobileCrane m(10);
    GantryCrane g(10);
    check(!m.canLift(8.5), "10 t Mobile crane refuses 8.5 t");
    check(m.canLift(8.0), "10 t Mobile crane accepts 8.0 t");
    check(g.canLift(8.5), "10 t Gantry crane accepts 8.5 t");
  }

  // 3. Container::create(4, 10, 1) throws InvalidValueException.
  {
    bool thrown = false;
    try
    {
      Container *bad = Container::create(4, 10, 1);
      delete bad; // never reached
    }
    catch (const InvalidValueException &e)
    {
      thrown = true;
      cout << "  caught: " << e.what() << endl;
    }
    check(thrown, "create(4, 10, 1) throws InvalidValueException");
  }

  // 4. A 36 t container throws and takes no ID.
  {
    bool thrown = false;
    try
    {
      StandardContainer heavy(36, 1);
      (void)heavy;
    }
    catch (const InvalidValueException &e)
    {
      thrown = true;
      cout << "  caught: " << e.what() << endl;
    }
    check(thrown, "36 t container throws InvalidValueException");
  }

  // 5. clone() of a Reefer still prints the Reefer note (no slicing).
  {
    ReeferContainer original(5, 2);
    Container *copy = original.clone();
    cout << "  cloned object: ";
    copy->displayDetails();
    check(copy->requiredLift() > 5.0 && copy->requiredLift() < 5.6,
          "cloned Reefer keeps its 1.1 lift factor");
    delete copy;
  }

  // 6. Static vs dynamic binding through a base pointer.
  {
    HazardousContainer h(10, 1);
    Container *p = &h;
    cout << "  p->showLabel():      ";
    p->showLabel(); // STATIC: pointer type decides -> Container::showLabel
    cout << "  p->displayDetails(): ";
    p->displayDetails(); // DYNAMIC: object type decides -> Hazardous version
    cout << "  h.showLabel():       ";
    h.showLabel(); // STATIC: compile-time type -> Hazardous version
  }

  cout << (failures == 0 ? "ALL CHECKS PASSED" : "SOME CHECKS FAILED") << endl;
  return failures == 0 ? 0 : 1;
}
