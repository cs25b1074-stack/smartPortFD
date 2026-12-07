#ifndef CONTAINER_H
#define CONTAINER_H
// All containers are the standard 20-foot size (1 TEU); only weight and type vary.
// Container is abstract: create one of the three derived classes (or use Container::create).
class Container
{
private:
  int containerID;
  double weight;                 // tonnes, 0.1 to 35
  int destination;               // 1 to 15, from the places list
  char status[20];               // "Waiting", "Loaded" or "Too heavy"
  static int nextID;             // shared ID counter
  static const char *places[15]; // the 15 destinations shown as MCQ
protected:
  char type[20];                 // set by each derived constructor
  Container(double w, int d);    // validates, throws InvalidValueException
public:
  virtual ~Container() {}
  virtual Container *clone() const = 0;   // pure virtual: Container is abstract
  virtual double requiredLift() = 0;      // weight x safety factor
  virtual void displayDetails();          // derived classes extend this
  void showLabel();                       // NON-virtual on purpose (static binding)
  int getContainerID() const;
  double getWeight() const;
  const char *getType() const;
  int getDestination() const;
  const char *getStatus() const;
  void setStatus(const char s[]);
  static const char *getPlaceName(int number); // number 1 to 15
  // factory: 1 = Hazardous, 2 = Reefer, 3 = Standard; throws on bad type or values
  static Container *create(int typeChoice, double w, int d);
};

class HazardousContainer : public Container
{
public:
  HazardousContainer(double w, int d);
  virtual Container *clone() const;
  virtual double requiredLift();          // weight * 1.5
  virtual void displayDetails();
  void showLabel();                       // non-virtual, hides Container::showLabel
};

class ReeferContainer : public Container
{
public:
  ReeferContainer(double w, int d);
  virtual Container *clone() const;
  virtual double requiredLift();          // weight * 1.1
  virtual void displayDetails();
  void showLabel();
};

class StandardContainer : public Container
{
public:
  StandardContainer(double w, int d);
  virtual Container *clone() const;
  virtual double requiredLift();          // weight * 1.0
  virtual void displayDetails();
  void showLabel();
};
#endif
