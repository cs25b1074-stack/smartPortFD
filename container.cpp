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

// Validates first and only then takes an ID, so a rejected container never uses one up.
Container::Container(double w, int d)
{
  if (!(w >= 0.1 && w <= 35))
    throw InvalidValueException("Weight must be between 0.1 and 35 tonnes.");
  if (d < 1 || d > 15)
    throw InvalidValueException("Destination must be between 1 and 15.");

  weight = w;
  destination = d;
  type[0] = '\0'; // derived constructor fills this in
  strcpy(status, "Waiting");
  containerID = nextID;
  nextID++;
}

void Container::displayDetails()
{
  cout << "C" << containerID << " | " << type << " | " << weight
       << " t | To: " << getPlaceName(destination) << " | " << status << endl;
}

// Static binding: which version runs is decided by the pointer/object type at compile time.
void Container::showLabel()
{
  cout << "[Container label] C" << containerID << endl;
}

const char *Container::getPlaceName(int number)
{
  if (number < 1 || number > 15)
    return "Unknown";
  return places[number - 1];
}

int Container::getContainerID() const { return containerID; }
double Container::getWeight() const { return weight; }
const char *Container::getType() const { return type; }
int Container::getDestination() const { return destination; }
const char *Container::getStatus() const { return status; }
void Container::setStatus(const char s[])
{
  strncpy(status, s, 19);
  status[19] = '\0';
}

Container *Container::create(int typeChoice, double w, int d)
{
  if (typeChoice == 1)
    return new HazardousContainer(w, d);
  if (typeChoice == 2)
    return new ReeferContainer(w, d);
  if (typeChoice == 3)
    return new StandardContainer(w, d);
  throw InvalidValueException("Container type must be 1, 2 or 3.");
}

// ---------- HazardousContainer ----------
HazardousContainer::HazardousContainer(double w, int d) : Container(w, d)
{
  strcpy(type, "Hazardous");
}
Container *HazardousContainer::clone() const { return new HazardousContainer(*this); }
double HazardousContainer::requiredLift() { return getWeight() * 1.5; }
void HazardousContainer::displayDetails()
{
  Container::displayDetails();
  cout << "    Note: needs special handling." << endl;
}
void HazardousContainer::showLabel()
{
  cout << "[Hazardous label] C" << getContainerID() << " - DANGER" << endl;
}

// ---------- ReeferContainer ----------
ReeferContainer::ReeferContainer(double w, int d) : Container(w, d)
{
  strcpy(type, "Reefer");
}
Container *ReeferContainer::clone() const { return new ReeferContainer(*this); }
double ReeferContainer::requiredLift() { return getWeight() * 1.1; }
void ReeferContainer::displayDetails()
{
  Container::displayDetails();
  cout << "    Note: keep refrigerated." << endl;
}
void ReeferContainer::showLabel()
{
  cout << "[Reefer label] C" << getContainerID() << " - KEEP COLD" << endl;
}

// ---------- StandardContainer ----------
StandardContainer::StandardContainer(double w, int d) : Container(w, d)
{
  strcpy(type, "Standard");
}
Container *StandardContainer::clone() const { return new StandardContainer(*this); }
double StandardContainer::requiredLift() { return getWeight(); }
void StandardContainer::displayDetails()
{
  Container::displayDetails();
  cout << "    Note: no special handling." << endl;
}
void StandardContainer::showLabel()
{
  cout << "[Standard label] C" << getContainerID() << endl;
}
