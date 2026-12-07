#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H
#include <exception>
#include <cstring>
class PortException : public std::exception
{
protected:
  char message[100];

public:
  PortException(const char *msg)
  {
    strncpy(message, msg, 99);
    message[99] = '\0';
  }
  virtual const char *what() const throw() { return message; }
};
class InvalidValueException : public PortException
{ // bad weight, length, lift...
public:
  InvalidValueException(const char *m) : PortException(m) {}
};
class CapacityException : public PortException
{ // ship full, wrong destination
public:
  CapacityException(const char *m) : PortException(m) {}
};
class NotFoundException : public PortException
{ // bad index, missing ship or crane
public:
  NotFoundException(const char *m) : PortException(m) {}
};
class InputException : public PortException
{ // cin hit end-of-file
public:
  InputException(const char *m) : PortException(m) {}
};
#endif
