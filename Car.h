#ifndef CAR_H
#define CAR_H
#include "Vehicle.h"

class Car : public Vehicle {
protected:
	int _num_doors = 0;
	int _seat_count = 0;
	std::string _fuel_type;
	std::string _transmission;
	double _calculate_fuel_efficiency();
public:
	void displayInfo();
	std::string toDict();
	void fromDict(const std::string& line);
};

#endif