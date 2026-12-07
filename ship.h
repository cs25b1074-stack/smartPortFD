#ifndef SHIP_H
#define SHIP_H
#include "container.h"
class Ship
{
private:
  int shipID;
  double length;     // metres, 20 to 400
  double depth;      // metres needed, 2 to 25
  int destination;   // 1 to 15, same list as containers
  Container **cargo; // dynamic array of owned pointers, size = capacity
  int count;         // containers on board
  int capacity;      // max containers, 1 to 15, fixed
  char status[20];   // "Waiting", "Docked", "Departed" or "No berth fits"
  static int nextID;
  void copyFrom(const Ship &other); // deep copy, used by copy constructor and =
  void freeCargo();                 // deletes each container in the cargo array

public:
  Ship();
  Ship(double len, double dep, int dest, int cap); // checks all values, and throws exception if anything is wrong
  Ship(const Ship &other);                         // copy constructor
  Ship &operator=(const Ship &other);              // assignment
  ~Ship();                                         // frees the cargo array

  Ship &operator+=(const Container &c); // add a clone of a container if there is room, throws capacityexception
  bool isValid() const;
  bool isFull() const;
  void displayDetails() const;

  int getShipID() const;
  double getLength() const;
  double getDepth() const;
  int getDestination() const;
  int getCount() const;
  int getCapacity() const;
  const char *getStatus() const;
  void setStatus(const char s[]);
  Container &getContainer(int index); // throws NotFoundException
};
#endif