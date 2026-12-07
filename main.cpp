#include <iostream>
#include "port.h"
#include "exceptions.h"
using namespace std;

// Input helpers: all keyboard input lives in main.cpp.
// If the user types something that is not a number, cin goes into a "fail"
// state. We clear it and throw away the rest of the line, then ask again.
// If cin hit end-of-file (Ctrl+D / Ctrl+Z) there is nothing left to read,
// so we throw InputException and let main() end the program cleanly.
void recoverInput()
{
  if (cin.eof())
  {
    throw InputException("No more input (end of file)");
  }
  cin.clear();            // leave the fail state
  cin.ignore(1000, '\n'); // drop the bad characters
}

// FUNCTION TEMPLATE: one readValue for every number type.
// readValue("Choose: ", 1, 5)         -> the compiler makes an int version
// readValue("Length: ", 20.0, 500.0)  -> the compiler makes a double version
// Both versions are generated at compile time (static binding).
// readValue("x", 1, 5.0) would NOT compile: T cannot be int and double at once.
template <class T>
T readValue(const char prompt[], T min, T max)
{
  T v;
  cout << prompt;
  while (!(cin >> v) || v < min || v > max)
  {
    if (cin.fail())
    {
      recoverInput();
    }
    cout << "  Enter a number from " << min << " to " << max << ": ";
  }
  return v;
}

bool readYesNo(const char prompt[])
{
  char c;
  cout << prompt;
  while (!(cin >> c) || (c != 'y' && c != 'n'))
  {
    if (cin.fail())
    {
      recoverInput();
    }
    cout << "  Type y or n: ";
  }
  return c == 'y';
}

void showWelcome()
{
  cout << "==========================================\n";
  cout << "   WELCOME TO THE SMART PORT SIMULATOR\n";
  cout << "==========================================\n";
  cout << " Manage ships, berths, cranes and containers\n";
  cout << " and watch your port in action.\n";
  cout << "==========================================\n";
}

void setupPort(Port &port)
{
  if (port.getBerthCount() > 0)
  {
    cout << "\nThe port is already set up.\n";
    return;
  }
  cout << "\n--- SET UP THE PORT ---\n";
  int n = readValue("How many berths? (1-5): ", 1, 5);
  port.setupBerths(n);
  for (int i = 0; i < n; i++)
  {
    bool created = false;
    while (!created) // re-ask this berth until its values are accepted
    {
      cout << "\nBerth " << i + 1 << endl;
      double len = readValue("  Length (m, 20-500): ", 20.0, 500.0);
      double dep = readValue("  Water depth (m, 2-30): ", 2.0, 30.0);
      double lift = readValue("  Crane max lift (t, 1-100): ", 1.0, 100.0);
      cout << "  Crane type: 1) Gantry  2) Mobile\n";
      int craneType = readValue("  Choose crane type: ", 1, 2);
      try
      {
        port.setBerth(i, Berth(len, dep, lift, craneType)); // Berth checks every value
        created = true;
        cout << "  Berth " << i + 1 << " created with its crane.\n";
      }
      catch (const InvalidValueException &e) // caught by reference: no slicing
      {
        cout << "  Berth not created: " << e.what() << ". Please try again.\n";
      }
    }
  }
  cout << "\nPort is ready: " << n << " berths, " << n << " cranes.\n";
}

void addContainers(Port &port)
{
  if (port.getBerthCount() == 0)
  {
    cout << "\nPlease set up the port first (option 1).\n";
    return;
  }
  cout << "\n--- ADD CONTAINERS --- (max 15 in the port)\n";
  while (port.totalContainers() < 15 && readYesNo("\nAdd a container? (y/n): "))
  {
    cout << "Type: 1) Hazardous  2) Reefer  3) Standard\n";
    int t = readValue("Choose type: ", 1, 3);
    double w = readValue("Weight (t, 0.1-35): ", 0.1, 35.0);
    cout << "Destination:\n";
    for (int i = 1; i <= 15; i++)
      cout << "  " << i << ") " << Container::getPlaceName(i) << endl;
    int d = readValue("Choose destination: ", 1, 15);
    Container *c = NULL;
    try
    {
      int s = port.findShip(d);
      if (s == -1)
      { // first container for this place
        cout << "New ship needed for " << Container::getPlaceName(d) << ".\n";
        double len = readValue("  Ship length (m, 20-400): ", 20.0, 400.0);
        double dep = readValue("  Depth needed (m, 2-25): ", 2.0, 25.0);
        int cap = readValue("  Max containers (1-15): ", 1, 15);
        port.addShip(Ship(len, dep, d, cap));
        s = port.getShipCount() - 1;
        cout << "  Ship " << port.getShip(s).getShipID() << " created.\n";
      }
      Ship &ship = port.getShip(s);
      if (ship.isFull())
      {
        throw CapacityException("Ship is full");
      }
      c = Container::create(t, w, d); // Container is abstract: the factory picks the class
      ship += *c;                     // the ship stores its own clone()
      delete c;
      c = NULL;
      cout << "Added to Ship " << ship.getShipID() << " (" << port.totalContainers() << " of 15)\n";
    }
    catch (const InputException &)
    {
      delete c;
      throw; // not ours to handle: main() ends the program
    }
    catch (const CapacityException &e)
    {
      delete c;
      cout << "Container not added: " << e.what() << ".\n";
    }
    catch (const InvalidValueException &e)
    {
      delete c;
      cout << "Container not added: " << e.what() << ".\n";
    }
    catch (const PortException &e)
    {
      delete c;
      cout << "Container not added: " << e.what() << ".\n";
    }
  }
  if (port.totalContainers() == 15)
    cout << "Limit reached: 15 containers.\n";
}

void runSimulation(Port &port)
{
  if (port.getShipCount() == 0)
  {
    cout << "\nAdd containers first (option 2).\n";
    return;
  }
  while (!port.isFinished())
  {
    int c = readValue("\n1) Next step  2) Run to end  3) Back to menu\nChoose: ", 1, 3);
    if (c == 3)
      return;
    if (c == 1)
      port.step();
    if (c == 2)
      while (!port.isFinished())
        port.step();
  }
  cout << "\nAll ships have left. Simulation complete.\n";
  port.displayStatus();
}

// Menu option 6: STATIC vs DYNAMIC binding, side by side.
// showLabel() is NOT virtual, displayDetails() IS virtual.
void bindingDemo()
{
  cout << "\n--- STATIC vs DYNAMIC BINDING ---\n";
  cout << "(This demo container gets its own ID, so it uses up one container number.)\n";
  HazardousContainer h(10, 1);
  Container *p = &h; // base-class pointer to a derived object

  cout << "\n1) p->showLabel()       [non-virtual, through Container*]\n   ";
  p->showLabel(); // STATIC: the pointer type decides -> Container::showLabel
  cout << "   The compiler chose Container::showLabel from the pointer type.\n";

  cout << "\n2) p->displayDetails()  [virtual, through Container*]\n   ";
  p->displayDetails(); // DYNAMIC: the object type decides -> Hazardous version
  cout << "   At run time the Hazardous version ran: it adds the handling note.\n";

  cout << "\n3) h.showLabel()        [non-virtual, on the object itself]\n   ";
  h.showLabel(); // STATIC: the object type is known at compile time -> Hazardous one
  cout << "   The compiler knows h is a HazardousContainer, so its own version ran.\n";

  cout << "\n4) p->requiredLift()    [virtual] = " << p->requiredLift()
       << " t (10 t x 1.5 safety factor)\n";
  cout << "   This is exactly the call Port::step() makes for every container.\n";
}

int main()
{
  Port port;
  showWelcome();
  int choice = 0;
  while (choice != 5)
  {
    try
    {
      cout << "\nMAIN MENU\n  1) Set up the port\n  2) Add containers\n  3) View port status\n";
      choice = readValue("  4) Run simulation\n  5) Exit\n  6) OOP demo: static vs dynamic binding\nChoose: ", 1, 6);
      if (choice == 1)
        setupPort(port);
      if (choice == 2)
        addContainers(port);
      if (choice == 3)
        port.displayStatus();
      if (choice == 4)
        runSimulation(port);
      if (choice == 6)
        bindingDemo();
    }
    // Derived exceptions first, the base class last, all caught by const reference.
    catch (const InputException &e)
    {
      cout << "\n" << e.what() << ". Closing the simulator.\n";
      choice = 5; // leave the menu cleanly
    }
    catch (const InvalidValueException &e)
    {
      cout << "\nInvalid value: " << e.what() << endl;
    }
    catch (const CapacityException &e)
    {
      cout << "\nNo room: " << e.what() << endl;
    }
    catch (const NotFoundException &e)
    {
      cout << "\nNot found: " << e.what() << endl;
    }
    catch (const PortException &e)
    {
      cout << "\nPort error: " << e.what() << endl;
    }
    catch (const std::exception &e) // anything else, e.g. std::bad_alloc
    {
      cout << "\nUnexpected error: " << e.what() << endl;
    }
  }
  cout << "\nThank you for using the Smart Port Simulator. Goodbye!\n";
  return 0;
}
