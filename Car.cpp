#include "Car.h"
#include <iostream>
#include <sstream>

double Car::_calculate_fuel_efficiency() {
	if (_fuel_consumed == 0)
		return 0;
	return _dis_travelled / _fuel_consumed;
}

void Car::displayInfo() {
	Vehicle::displayInfo();
	std::cout << "Car Number of Doors: " << _num_doors << std::endl;
	std::cout << "Car Number of Seats: " << _seat_count << std::endl;
	std::cout << "Car Fuel Type: " << _fuel_type << std::endl;
	std::cout << "Transmission: " << _transmission << std::endl;
	std::cout << "Car Fuel Efficiency: " << _calculate_fuel_efficiency() << std::endl;
}

std::string Car::toDict() {
	return Vehicle::toDict() + "," + std::to_string(_num_doors) + "," + std::to_string(_seat_count) + "," + _fuel_type + "," + _transmission;
}

void Car::fromDict(const std::string& line) {
	Vehicle::fromDict(line);
	std::stringstream ss(line);
	std::string token;
	int index = 0;
	while (getline(ss, token, ',')) {
		if (index >= 12) {
			if (index == 12) _num_doors = stoi(token);
			else if (index == 13) _seat_count = stoi(token);
			else if (index == 14) _fuel_type = token;
			else if (index == 15) _transmission = token;
		}
		index++;
	}
}