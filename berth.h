#ifndef BERTH_H
#define BERTH_H
#include "crane.h"
class Berth
{
private:
  int berthID;
  double length;     // metres, 20 to 500
  double depth;      // metres, 2 to 30
  Crane *crane;      // COMPOSITION: every berth owns one crane (NULL for an empty berth)
  int dockedShipID;  // 0 means the berth is free
  static int nextID; // shared ID counter
  void copyFrom(const Berth &other); // deep copy, used by copy constructor and =
public:
  Berth(); // empty berth, everything 0, no crane
  Berth(double len, double dep, double lift, int craneType); // checks all four values
  Berth(const Berth &other);                  // deep copy of the owned crane
  Berth &operator=(const Berth &other);       // deep copy, handles self-assignment
  ~Berth();                                   // deletes the owned crane
  bool isValid();
  bool isFree();
  bool canFit(double shipLength, double shipDepth);
  bool dock(int shipID); // false if the berth is busy
  void release();        // ship leaves, berth becomes free
  void displayDetails();
  int getBerthID();
  int getDockedShipID();
  Crane &getCrane(); // reference to this berth's crane, throws if there is none
};
#endif
