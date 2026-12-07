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

// Starts empty (invalid). Only if the length, depth, crane and crane type are all fine
// does it become a real berth. Everything is validated BEFORE the new, so a throwing
// constructor never leaks a crane and never wastes a berthID.
// craneType: 1 = GantryCrane, 2 = MobileCrane
Berth::Berth(double len, double dep, double lift, int craneType)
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
  if (craneType != 1 && craneType != 2)
  {
    throw InvalidValueException("Crane type must be 1 (Gantry) or 2 (Mobile)");
  }

  if (craneType == 1)
  {
    crane = new GantryCrane(lift); // COMPOSITION: the berth makes its own crane
  }
  else
  {
    crane = new MobileCrane(lift);
  }
  length = len;
  depth = dep;
  berthID = nextID; // only valid berths get an ID
  nextID++;
}

// Deep copy: the copy gets its own crane of the same real type.
void Berth::copyFrom(const Berth &other)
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

Berth::Berth(const Berth &other)
{
  copyFrom(other);
}

// Exception-safe: the new crane is cloned BEFORE the old one is deleted, so a failed
// clone leaves this berth exactly as it was.
Berth &Berth::operator=(const Berth &other)
{
  if (this == &other)
  {
    return *this; // berth = berth; nothing to do
  }

  Crane *newCrane = NULL;
  if (other.crane != NULL)
  {
    newCrane = other.crane->clone(); // may throw; nothing is changed yet
  }

  berthID = other.berthID;
  length = other.length;
  depth = other.depth;
  dockedShipID = other.dockedShipID;
  delete crane; // free the old crane only after the clone succeeded
  crane = newCrane;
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
  if (crane == NULL)
  {
    cout << "no crane -- "; // empty berth: nothing to describe, and nothing to crash on
  }
  else
  {
    cout << crane->getTypeName() << " crane max " << crane->getMaxLift() << " t -- ";
  }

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
  if (crane == NULL)
  {
    throw NotFoundException("Berth has no crane");
  }
  return *crane;
}
