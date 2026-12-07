#include "port.h"
#include "exceptions.h"
#include <iostream>
#include <cstring>
using namespace std;

Port::Port()
{
  stepNumber = 0; // berths and ships start empty (DynArray's constructor)
}
Port::~Port()
{
  // Nothing here: the DynArray destructors free both arrays automatically.
}
void Port::setupBerths(int n)
{
  for (int i = 0; i < n; i++)
  {
    berths.add(Berth()); // n empty berths, filled in later by setBerth
  }
}
void Port::setBerth(int index, Berth b)
{
  if (index < 0 || index >= berths.size())
  {
    throw NotFoundException("No berth with that number");
  }
  berths[index] = b; // Berth::operator= deep-copies the crane
}

int Port::findShip(int destination)
{
  for (int i = 0; i < ships.size(); i++)
  {
    if (ships[i].getDestination() == destination)
    {
      return i;
    }
  }
  return -1;
}

int Port::findShipByID(int id)
{
  for (int i = 0; i < ships.size(); i++)
  {
    if (ships[i].getShipID() == id)
    {
      return i;
    }
  }
  return -1;
}

void Port::addShip(Ship s)
{
  ships.add(s); // the template grows the array (and cleans up + rethrows on failure)
}

int Port::totalContainers()
{
  int total = 0;
  for (int i = 0; i < ships.size(); i++)
  {
    total = total + ships[i].getCount();
  }
  return total;
}

void Port::step()
{
  stepNumber++;
  cout << "\n--- Step " << stepNumber << " ---\n";

  // PART 1: every docked ship loads all its containers, then departs
  for (int b = 0; b < berths.size(); b++)
  {
    if (berths[b].isFree())
    {
      continue; // no ship here
    }

    int shipIndex = findShipByID(berths[b].getDockedShipID());
    if (shipIndex == -1)
    {
      throw NotFoundException("A berth holds a ship the port does not know");
    }
    Ship &ship = ships[shipIndex];
    Crane &crane = berths[b].getCrane(); // really a GantryCrane or a MobileCrane

    for (int i = 0; i < ship.getCount(); i++)
    {
      Container &c = ship.getContainer(i); // really Hazardous, Reefer or Standard

      // DYNAMIC BINDING: Port only sees Container& and Crane&. At run time,
      // requiredLift() runs the version of the container's real class
      // (x1.5, x1.1 or x1.0) and canLift() runs the version of the crane's
      // real class (Mobile allows only 80% of its rating).
      double need = c.requiredLift();
      if (crane.canLift(need))
      {
        c.setStatus("Loaded");
        cout << "Berth " << b + 1 << ": " << crane.getTypeName() << " crane loaded C"
             << c.getContainerID() << " (" << c.getType() << ", needs " << need << " t)" << endl;
      }
      else
      {
        c.setStatus("Too heavy");
        cout << "Berth " << b + 1 << ": C" << c.getContainerID() << " (" << c.getType()
             << ", needs " << need << " t) is too heavy for the " << crane.getTypeName()
             << " crane" << endl;
      }
    }

    ship.setStatus("Departed");
    berths[b].release();
    cout << "Ship " << ship.getShipID() << " departed" << endl;
  }

  // PART 2: every waiting ship docks at a free berth it fits in
  for (int i = 0; i < ships.size(); i++)
  {
    if (strcmp(ships[i].getStatus(), "Waiting") != 0)
    {
      continue; // only waiting ships try to dock
    }

    // first check: does this ship fit in ANY berth at all?
    bool fits = false;
    for (int b = 0; b < berths.size(); b++)
    {
      if (berths[b].canFit(ships[i].getLength(), ships[i].getDepth()))
      {
        fits = true;
      }
    }

    if (!fits)
    {
      ships[i].setStatus("No berth fits");
      cout << "Ship " << ships[i].getShipID() << " is too big for every berth" << endl;
      continue;
    }

    // it fits somewhere, so try to dock at a free berth
    for (int b = 0; b < berths.size(); b++)
    {
      if (berths[b].canFit(ships[i].getLength(), ships[i].getDepth()) && berths[b].isFree())
      {
        berths[b].dock(ships[i].getShipID());
        ships[i].setStatus("Docked");
        cout << "Ship " << ships[i].getShipID() << " docked at Berth " << b + 1 << endl;
        break;
      }
    }
  }
}

bool Port::isFinished()
{
  for (int i = 0; i < ships.size(); i++)
  {
    if (strcmp(ships[i].getStatus(), "Waiting") == 0)
    {
      return false;
    }
    if (strcmp(ships[i].getStatus(), "Docked") == 0)
    {
      return false;
    }
  }
  return true;
}

void Port::displayStatus()
{
  cout << "\n--- PORT STATUS ---\n";
  for (int b = 0; b < berths.size(); b++)
  {
    berths[b].displayDetails();
  }
  if (ships.size() == 0)
  {
    cout << "No ships yet.\n";
  }
  for (int i = 0; i < ships.size(); i++)
  {
    ships[i].displayDetails();
  }
  cout << "Containers: " << totalContainers() << " of 15\n";
}
int Port::getBerthCount()
{
  return berths.size();
}
int Port::getShipCount()
{
  return ships.size();
}
Ship &Port::getShip(int index)
{
  if (index < 0 || index >= ships.size())
  {
    throw NotFoundException("No ship with that number");
  }
  return ships[index];
}
