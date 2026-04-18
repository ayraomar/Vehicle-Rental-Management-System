#include "Bike.h"
#include <sstream>

void Bike::displayInfo() {
	Vehicle::displayInfo();
	std::cout << "Bike Type: " << _bike_type << std::endl;
	std::cout << "Bike Engine Capacity: " << _eng_capacity << std::endl;
}

// Override toDict
std::string Bike::toDict() {
	return Vehicle::toDict() + "," + _bike_type + "," + std::to_string(_eng_capacity);
}

void Bike::fromDict(const std::string& line) {
	Vehicle::fromDict(line);
	std::stringstream ss(line);
	std::string token;
	int index = 0;
	while (std::getline(ss, token, ',')) {
		if (index >= 12) { // 12 is the base class last index
			if (index == 12) _bike_type = token;
			else if (index == 13) _eng_capacity = stod(token);
		}
		index++;
	}
}