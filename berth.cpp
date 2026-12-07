#include "berth.h"
#include "exceptions.h"
#include <iostream>
using namespace std;
int Berth::nextID = 1;
// Empty (invalid) berth: ID 0, no ship docked, no crane
Berth::Berth()
{
  berthID = 0;
  length = 0;
  depth = 0;
  crane = NULL;
  dockedShipID = 0;
}

// Starts empty (invalid). Only if the length, depth and crane are all fine does it become a real berth.
// Everything is validated BEFORE the new, so a throwing constructor never leaks a crane.
Berth::Berth(double len, double dep, double lift)
{
  berthID = 0;
  length = 0;
  depth = 0;
  crane = NULL;
  dockedShipID = 0;

  if (len < 20 || len > 500)
  {
    throw InvalidValueException("Berth length must be 20 to 500 m");
  }
  if (dep < 2 || dep > 30)
  {
    throw InvalidValueException("Berth depth must be 2 to 30 m");
  }
  if (lift < 1 || lift > 100)
  {
    throw InvalidValueException("Crane max lift must be 1 to 100 t");
  }

  length = len;
  depth = dep;
  crane = new GantryCrane(lift); // COMPOSITION: the berth makes its own crane
  berthID = nextID;              // only valid berths get an ID
  nextID++;
}

// Deep copy: the copy gets its own crane of the same real type.
Berth::Berth(const Berth &other)
{
  berthID = other.berthID;
  length = other.length;
  depth = other.depth;
  dockedShipID = other.dockedShipID;
  crane = NULL;
  if (other.crane != NULL)
  {
    crane = other.crane->clone();
  }
}

Berth &Berth::operator=(const Berth &other)
{
  if (this == &other)
  {
    return *this; // berth = berth; nothing to do
  }
  delete crane; // free the old crane first
  berthID = other.berthID;
  length = other.length;
  depth = other.depth;
  dockedShipID = other.dockedShipID;
  crane = NULL;
  if (other.crane != NULL)
  {
    crane = other.crane->clone();
  }
  return *this;
}

Berth::~Berth()
{
  delete crane;
}

bool Berth::isValid()
{
  if (berthID != 0)
  {
    return true;
  }
  return false;
}
bool Berth::isFree()
{
  if (dockedShipID == 0)
  {
    return true;
  }
  return false;
}
bool Berth::canFit(double shipLength, double shipDepth)
{
  if (shipLength <= length && shipDepth <= depth)
  {
    return true;
  }
  return false;
}
bool Berth::dock(int shipID)
{
  if (!isFree())
  {
    return false;
  }
  dockedShipID = shipID;
  return true;
}
void Berth::release()
{
  dockedShipID = 0;
}
void Berth::displayDetails()
{
  cout << "Berth " << berthID << " -- ";
  cout << length << " m long -- ";
  cout << depth << " m deep -- ";
  cout << "Crane max " << crane->getMaxLift() << " t -- ";

  if (isFree())
  {
    cout << "Free" << endl;
  }
  else
  {
    cout << "Ship " << dockedShipID << " docked" << endl;
  }
}
int Berth::getBerthID()
{
  return berthID;
}
int Berth::getDockedShipID()
{
  return dockedShipID;
}
Crane &Berth::getCrane()
{
  return *crane;
}
