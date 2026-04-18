#ifndef BIKE_H
#define BIKE_H
#include "Vehicle.h"
#include <iostream>

class Bike : public Vehicle {
protected:
	std::string _bike_type;
	double _eng_capacity;

public:
	void displayInfo();
	// Override toDict
	std::string toDict();
	void fromDict(const std::string& line);
};

#endif