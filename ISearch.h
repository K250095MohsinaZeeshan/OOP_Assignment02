#ifndef ISEARCH_H
#define ISEARCH_H

#include <string>
using namespace std;

/* Abstract Class 2: ISearch
 Justification: Marketplace::searchAndFilter() depends on this interface,
 not a concrete class, so it works uniformly with Car, Bike, or any
 future vehicle type added later — true open/closed principle.*/

class ISearch {
public:
    virtual bool matchesBrand(string b) = 0;  
    virtual bool matchesModel(string m) = 0;
    virtual bool matchesPrice(double p) = 0;
    virtual bool matchesYear(int y) = 0;
    virtual bool matchesMileage(int m) = 0;
    virtual double getPrice() = 0;
    virtual ~ISearch() {}
};

#endif
