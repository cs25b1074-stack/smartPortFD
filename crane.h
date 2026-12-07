#ifndef CRANE_H
#define CRANE_H
// Crane is ABSTRACT: a berth always owns one concrete kind of crane.
class Crane
{
protected:
  double maxLift; // tonnes, 1 to 100
public:
  Crane(double lift); // throws InvalidValueException
  virtual ~Crane() {}
  virtual bool canLift(double weight) const; // weight <= maxLift
  virtual Crane *clone() const = 0;
  virtual const char *getTypeName() const = 0;
  double getMaxLift() const;
};

// Lifts up to its full rated maxLift.
class GantryCrane : public Crane
{
public:
  GantryCrane(double lift); // throws InvalidValueException
  virtual Crane *clone() const;
  virtual const char *getTypeName() const;
};

// Only allows 80% of its rated maxLift.
class MobileCrane : public Crane
{
public:
  MobileCrane(double lift); // throws InvalidValueException
  virtual bool canLift(double weight) const;
  virtual Crane *clone() const;
  virtual const char *getTypeName() const;
};
#endif
