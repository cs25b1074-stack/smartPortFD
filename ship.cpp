#include "ship.h"
#include "exceptions.h"
#include <cstring>
#include <iostream>
using namespace std;

int Ship::nextID = 1;
// Empty (invalid) ship: ID 0, no cargo array
Ship::Ship()
{
  shipID = 0;
  length = 0;
  depth = 0;
  destination = 0;
  cargo = NULL;
  count = 0;
  capacity = 0;
  status[0] = '\0';
}

// Starts empty (invalid). Only if all four values are fine does it become a
// real ship.
Ship::Ship(double len, double dep, int dest, int cap)
{

  if (len < 20 || len > 400)
  {
    throw InvalidValueException("Ship length must be 20 to 400 m");
  }
  if (dep < 2 || dep > 25)
  {
    throw InvalidValueException("Ship depth must be 2 to 25 m");
  }
  if (dest < 1 || dest > 15)
  {
    throw InvalidValueException("Ship destination must be 1 to 15");
  }
  if (cap < 1 || cap > 15)
  {
    throw InvalidValueException("Ship capacity must be 1 to 15 containers");
  }
  length = len;
  depth = dep;
  destination = dest;
  capacity = cap;
  count = 0;
  cargo = new Container *[capacity];
  for (int i = 0; i < capacity; i++)
  {
    cargo[i] = NULL;
  }
  strncpy(status, "Waiting", 19);
  status[19] = '\0';
  shipID = nextID;
  nextID++;
}

void Ship::freeCargo()
{
  if (cargo != NULL)
  {
    for (int i = 0; i < count; i++)
    {
      delete cargo[i];
      cargo[i] = NULL;
    }
    delete[] cargo;
    cargo = NULL;
  }
  count = 0;
}
void Ship::copyFrom(const Ship &other)
{
  shipID = other.shipID; // a copy is the same ship: same ID
  length = other.length;
  depth = other.depth;
  destination = other.destination;
  capacity = other.capacity;
  count = 0;
  strncpy(status, other.status, 19);
  status[19] = '\0';
  if (capacity > 0)
  {
    cargo = new Container *[capacity];
    for (int i = 0; i < capacity; i++)
    {
      cargo[i] = NULL;
    }

    try
    {
      for (int i = 0; i < other.count; i++)
      {
        cargo[i] = other.cargo[i]->clone();
        count++;
      }
    }
    catch (...)
    {
      freeCargo();
      throw;
    }
  }
  else
  {
    cargo = NULL;
  }
}

Ship::Ship(const Ship &other)
{
  cargo = NULL;
  count = 0;
  capacity = 0;
  copyFrom(other);
}
Ship &Ship::operator=(const Ship &other)
{
  if (this == &other)
  {
    return *this; // ship = ship; nothing to do
  }
  freeCargo();
  copyFrom(other);
  return *this;
}

Ship::~Ship() { freeCargo(); }

Ship &Ship::operator+=(const Container &c)
{
  if (cargo == NULL || isFull())
  {
    throw CapacityException("Ship is full; cannot add container");
  }
  if (c.getDestination() != destination)
  {
    throw CapacityException("Container destination does not match ship");
  }

  cargo[count] = c.clone();
  count++;
  return *this;
}
bool Ship::isValid() const
{
  if (shipID != 0)
  {
    return true;
  }
  return false;
}
bool Ship::isFull() const
{
  if (count == capacity)
  {
    return true;
  }
  return false;
}
void Ship::displayDetails() const
{
  cout << "Ship " << shipID << " (" << Container::getPlaceName(destination)
       << ") -- ";
  cout << length << " m -- ";
  cout << "needs " << depth << " m depth -- ";
  cout << count << " of " << capacity << " containers -- ";
  cout << status << endl;

  for (int i = 0; i < count; i++)
  {
    cout << "    ";
    cargo[i]->displayDetails();
  }
}
int Ship::getShipID() const { return shipID; }
double Ship::getLength() const { return length; }
double Ship::getDepth() const { return depth; }
int Ship::getDestination() const { return destination; }
int Ship::getCount() const { return count; }
int Ship::getCapacity() const { return capacity; }
const char *Ship::getStatus() const { return status; }
void Ship::setStatus(const char s[])
{
  strncpy(status, s, 19);
  status[19] = '\0';
}
Container &Ship::getContainer(int index)
{
  if (index < 0 || index >= count)
  {
    throw NotFoundException("Container index out of range");
  }
  return *cargo[index];
}
