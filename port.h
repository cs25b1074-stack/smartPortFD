#ifndef PORT_H
#define PORT_H
#include "berth.h"
#include "ship.h"
#include "dynarray.h"
class Port
{
private:
  DynArray<Berth> berths; // TEMPLATE in use: a growable array of Berth
  DynArray<Ship> ships;   // the SAME template, now for Ship
  int stepNumber;
  int findShipByID(int id);
  // No copy constructor or operator= needed here: DynArray already forbids
  // copying, so the compiler refuses to copy a Port too.

public:
  Port();
  ~Port(); // nothing to free by hand: each DynArray frees itself
  void setupBerths(int n);
  void setBerth(int index, Berth b); // throws NotFoundException for a bad index
  int findShip(int destination); // index of the ship for that destination, or -1
  void addShip(Ship s); // DynArray::add rethrows if growing the array fails
  int totalContainers();
  void step();       // one simulation step, throws NotFoundException for a lost ship
  bool isFinished(); // true when no ship is waiting or docked
  void displayStatus();
  int getBerthCount();
  int getShipCount();
  Ship &getShip(int index); // throws NotFoundException for a bad index
};
#endif