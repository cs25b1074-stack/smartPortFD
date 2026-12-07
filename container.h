#ifndef CONTAINER_H
#define CONTAINER_H
// All containers are the standard 20-foot size (1 TEU); only weight and type vary.
// Container is ABSTRACT: only the three derived classes (or create()) make real objects.
class Container
{
protected:
  double weight;    // tonnes, 0.1 to 35
  char type[20];    // "Hazardous", "Reefer" or "Standard"
  int destination;  // 1 to 15, from the places list
  char status[20];  // "Waiting", "Loaded" or "Too heavy"
  Container(double w, int d); // validates, throws InvalidValueException
private:
  int containerID;               // 0 until the base constructor accepts the values
  static int nextID;             // shared ID counter
  static const char *places[15]; // the 15 destinations shown as MCQ
public:
  virtual ~Container() {}
  virtual Container *clone() const = 0; // pure virtual: Container is abstract
  virtual double requiredLift() = 0;    // weight x safety factor
  virtual void displayDetails();        // derived classes extend this
  void showLabel();                     // NON-virtual on purpose (static binding)
  static Container *create(int typeChoice, double w, int d); // factory, throws on bad type
  bool isValid() const;
  int getContainerID() const;
  double getWeight() const;
  const char *getType() const;
  int getDestination() const;
  const char *getStatus() const;
  void setStatus(const char s[]);
  static const char *getPlaceName(int number); // number 1 to 15
};

// typeChoice 1 -- lifts weight x 1.5
class HazardousContainer : public Container
{
public:
  HazardousContainer(double w, int d); // throws InvalidValueException
  virtual Container *clone() const;
  virtual double requiredLift();
  virtual void displayDetails();
  void showLabel(); // NON-virtual, shadows the base version
};

// typeChoice 2 -- lifts weight x 1.1
class ReeferContainer : public Container
{
public:
  ReeferContainer(double w, int d); // throws InvalidValueException
  virtual Container *clone() const;
  virtual double requiredLift();
  virtual void displayDetails();
  void showLabel(); // NON-virtual, shadows the base version
};

// typeChoice 3 -- lifts exactly the weight
class StandardContainer : public Container
{
public:
  StandardContainer(double w, int d); // throws InvalidValueException
  virtual Container *clone() const;
  virtual double requiredLift();
  virtual void displayDetails();
  void showLabel(); // NON-virtual, shadows the base version
};
#endif
