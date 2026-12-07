#ifndef DYNARRAY_H
#define DYNARRAY_H
#include "exceptions.h"
#include <cstddef>

// CLASS TEMPLATE: one growable array that works for ANY type T.
// Port uses it twice: DynArray<Ship> and DynArray<Berth>. The compiler writes
// a separate class for each T it is used with, at compile time.
//
// Template code must be fully written in the header: every file that uses
// DynArray<Ship> needs the whole body so the compiler can generate it.
//
// T must have a default constructor and operator= (Ship and Berth both do).
template <class T>
class DynArray
{
private:
  T *items;  // owned array made with new[]
  int count; // how many items are in it

  // Owning a raw array means copying must be handled (Rule of Three).
  // DynArray is never copied, so copying is forbidden: declared, never defined.
  DynArray(const DynArray &other);
  DynArray &operator=(const DynArray &other);

public:
  DynArray() : items(NULL), count(0) {}
  ~DynArray() { delete[] items; }

  // Grows the array by one and puts a copy of x at the end.
  // If any copy fails, the half-built array is freed and the error is RETHROWN;
  // the old array is untouched.
  void add(const T &x)
  {
    T *bigger = new T[count + 1];
    try
    {
      for (int i = 0; i < count; i++)
      {
        bigger[i] = items[i]; // T's operator= (deep copy for Ship and Berth)
      }
      bigger[count] = x;
    }
    catch (...)
    {
      delete[] bigger;
      throw;
    }
    delete[] items;
    items = bigger;
    count++;
  }

  // OPERATOR OVERLOADING inside a template: arr[i] works like a normal array,
  // but a bad index throws instead of reading random memory.
  T &operator[](int index)
  {
    if (index < 0 || index >= count)
    {
      throw NotFoundException("No item at that position");
    }
    return items[index];
  }

  int size() const { return count; }
};
#endif
