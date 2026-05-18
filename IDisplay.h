#ifndef IDISPLAY_H
#define IDISPLAY_H

/* Abstract Class 1: IDisplay
 Justification: Forces every displayable entity (Vehicle subclasses,
 User subclasses) to implement its own display logic. Hides internal
 details and allows polymorphic display via base pointers at runtime.*/
 
class IDisplay {
public:
    virtual void displayDetails() const = 0;  
    virtual void displayDashboard() = 0;  
    virtual ~IDisplay() {}
};

#endif
