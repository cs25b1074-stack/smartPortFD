#include "container.h"
#include "exceptions.h"
#include <iostream>
#include <cstring>
using namespace std;

int Container::nextID = 1;
const char *Container::places[15] = {
    "New York", "San Francisco", "Los Angeles", "London", "Rotterdam",
    "Hamburg", "Dubai", "Mumbai", "Chennai", "Singapore",
    "Shanghai", "Busan", "Tokyo", "Sydney", "Cape Town"};

// Validates FIRST, so a throwing constructor never wastes an ID.
// The real type name is set by the derived class.
Container::Container(double w, int d) : weight(0), destination(0), containerID(0)
{
  type[0] = '\0';
  status[0] = '\0';

  if (w < 0.1 || w > 35)
  {
    throw InvalidValueException("Container weight must be 0.1 to 35 t");
  }
  if (d < 1 || d > 15)
  {
    throw InvalidValueException("Container destination must be 1 to 15");
  }

  weight = w;
  destination = d;
  strcpy(status, "Waiting"); // waits at the port to be loaded
  containerID = nextID;      // only valid containers get an ID
  nextID++;
}

Container *Container::create(int typeChoice, double w, int d)
{
  if (typeChoice == 1)
  {
    return new HazardousContainer(w, d);
  }
  if (typeChoice == 2)
  {
    return new ReeferContainer(w, d);
  }
  if (typeChoice == 3)
  {
    return new StandardContainer(w, d);
  }
  throw InvalidValueException("Container type must be 1 (Hazardous), 2 (Reefer) or 3 (Standard)");
}

bool Container::isValid() const
{
  if (containerID != 0)
  {
    return true;
  }
  return false;
}

void Container::displayDetails()
{
  cout << "C" << containerID << " -- ";
  cout << type << " -- ";
  cout << weight << " t -- ";
  cout << "To: " << getPlaceName(destination) << " -- ";
  cout << status << endl;
}

// NON-virtual: the pointer's static type decides which one runs.
void Container::showLabel()
{
  cout << "Container label: C" << containerID << " -- " << type << endl;
}

const char *Container::getPlaceName(int number)
{
  if (number < 1 || number > 15)
  {
    return "Unknown";
  }
  return places[number - 1];
}

int Container::getContainerID() const
{
  return containerID;
}

double Container::getWeight() const
{
  return weight;
}

const char *Container::getType() const
{
  return type;
}

int Container::getDestination() const
{
  return destination;
}

const char *Container::getStatus() const
{
  return status;
}

void Container::setStatus(const char s[])
{
  strcpy(status, s);
}

// ---------------- HazardousContainer ----------------

HazardousContainer::HazardousContainer(double w, int d) : Container(w, d)
{
  strcpy(type, "Hazardous");
}

Container *HazardousContainer::clone() const
{
  return new HazardousContainer(*this);
}

double HazardousContainer::requiredLift()
{
  return weight * 1.5;
}

void HazardousContainer::displayDetails()
{
  Container::displayDetails();
  cout << "    Hazardous cargo: needs special handling" << endl;
}

void HazardousContainer::showLabel()
{
  cout << "Hazardous container label: C" << getContainerID() << " -- handle with care" << endl;
}

// ---------------- ReeferContainer ----------------

ReeferContainer::ReeferContainer(double w, int d) : Container(w, d)
{
  strcpy(type, "Reefer");
}

Container *ReeferContainer::clone() const
{
  return new ReeferContainer(*this);
}

double ReeferContainer::requiredLift()
{
  return weight * 1.1;
}

void ReeferContainer::displayDetails()
{
  Container::displayDetails();
  cout << "    Reefer cargo: keep refrigerated" << endl;
}

void ReeferContainer::showLabel()
{
  cout << "Reefer container label: C" << getContainerID() << " -- keep refrigerated" << endl;
}

// ---------------- StandardContainer ----------------

StandardContainer::StandardContainer(double w, int d) : Container(w, d)
{
  strcpy(type, "Standard");
}

Container *StandardContainer::clone() const
{
  return new StandardContainer(*this);
}

double StandardContainer::requiredLift()
{
  return weight;
}

void StandardContainer::displayDetails()
{
  Container::displayDetails();
  cout << "    Standard cargo: no special handling" << endl;
}

void StandardContainer::showLabel()
{
  cout << "Standard container label: C" << getContainerID() << " -- no special handling" << endl;
}
