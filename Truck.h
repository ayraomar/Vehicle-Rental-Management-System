#ifndef TRUCK_H
#define TRUCK_H
#include "Vehicle.h"

class Truck : public Vehicle {
protected:
	int _cargo_capacity;
	int _axles;
	bool _is_heavy_vehicle;

public:
	void displayInfo();
	std::string toDict();
	void fromDict(const std::string& line);
};

#endif