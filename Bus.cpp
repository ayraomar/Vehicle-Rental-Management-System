#include "Bus.h"
#include <iostream>
#include <sstream>

void Bus::displayInfo() {
	Vehicle::displayInfo();
	std::cout << "Bus Capacity: " << _capacity << std::endl;
	std::cout << "Bus Route Type: " << _route_type << std::endl;
}

std::string Bus::toDict() {
	return Vehicle::toDict() + "," + std::to_string(_capacity) + "," + _route_type;
}

void Bus::fromDict(const std::string& line) {
	Vehicle::fromDict(line);
	std::stringstream ss(line);
	std::string token;
	int index = 0;
	while (getline(ss, token, ',')) {
		if (index >= 12) {
			if (index == 12) _capacity = stoi(token);
			else if (index == 13) _route_type = token;
		}
		index++;
	}
}