#include "crane.h"
#include "exceptions.h"

Crane::Crane(double lift)
{
  if (lift < 1 || lift > 100)
  {
    throw InvalidValueException("Crane max lift must be 1 to 100 t");
  }
  maxLift = lift;
}

bool Crane::canLift(double weight) const
{
  if (weight <= maxLift)
  {
    return true;
  }
  return false;
}

double Crane::getMaxLift() const
{
  return maxLift;
}

// ---------------- GantryCrane ----------------

GantryCrane::GantryCrane(double lift) : Crane(lift)
{
}

Crane *GantryCrane::clone() const
{
  return new GantryCrane(*this);
}

const char *GantryCrane::getTypeName() const
{
  return "Gantry";
}

// ---------------- MobileCrane ----------------

MobileCrane::MobileCrane(double lift) : Crane(lift)
{
}

// 80% of the rated lift, compared without rounding surprises.
bool MobileCrane::canLift(double weight) const
{
  if (weight * 100.0 <= maxLift * 80.0)
  {
    return true;
  }
  return false;
}

Crane *MobileCrane::clone() const
{
  return new MobileCrane(*this);
}

const char *MobileCrane::getTypeName() const
{
  return "Mobile";
}
