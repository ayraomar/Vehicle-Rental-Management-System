#ifndef BUS_H
#define BUS_H
#include "Vehicle.h"

class Bus : public Vehicle {
protected:
	int _capacity;
	std::string _route_type;
public:
	void displayInfo();
	std::string toDict();
	void fromDict(const std::string& line);
};

#endif
