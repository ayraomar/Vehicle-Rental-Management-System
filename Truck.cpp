#include "Truck.h"
#include <iostream>
#include <sstream>

void Truck::displayInfo() {
	Vehicle::displayInfo();
	std::cout << "Truck Cargo Capacity: " << _cargo_capacity << std::endl;
	std::cout << "Axles: " << _axles << std::endl;
	std::cout << "Is Vehicle Heavy? (1/0)" << _is_heavy_vehicle << std::endl;
}

std::string Truck::toDict() {
	return Vehicle::toDict() + "," + std::to_string(_cargo_capacity) + "," + std::to_string(_axles) + "," + (_is_heavy_vehicle ? "1" : "0");
}

void Truck::fromDict(const std::string& line) {
	Vehicle::fromDict(line);
	std::stringstream ss(line);
	std::string token;
	int index = 0;
	while (getline(ss, token, ',')) {
		if (index >= 12) {
			if (index == 12) _cargo_capacity = stoi(token);
			else if (index == 13) _axles = stoi(token);
			else if (index == 14) _is_heavy_vehicle = (token == "1");
		}
		index++;
	}
}