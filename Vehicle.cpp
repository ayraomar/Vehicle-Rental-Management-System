#include "Vehicle.h"
#include <fstream>
#include <sstream>

Vehicle::Vehicle() {
	_vehicle_id = "0";
	_license_plate = "";
	_year = 2000;
	_rate_per_day = 0.0;
	_status = "Available";
}

Vehicle::Vehicle(std::string id, std::string plate, std::string brand, std::string model, int year, double rate) {
	_vehicle_id = id;
	_license_plate = plate;
	_brand = brand;
	_model = model;
	_year = year;
	_rate_per_day = rate;
	_status = "Available";
	_maintenance_due = false;
	_odometer = 0;
}

void Vehicle::updateOdometer() {
	_odometer = _odometer + _dis_travelled;
	_dis_travelled = 0;
	if (_odometer >= 5000) {
		scheduleMaintenance();   // automatically mark maintenance due
	}
}

void Vehicle::scheduleMaintenance() {
	_maintenance_due = true;
	std::cout << "Vehicle scheduled for maintenance" << std::endl;
}

void Vehicle::displayInfo() const {

	std::cout << "Vehicle Information: " << std::endl;
	std::cout << "Vehicle Id: " << _vehicle_id << std::endl;
	std::cout << "Vehicle License Plate: " << _license_plate << std::endl;
	std::cout << "Vehicle Status: " << _status << std::endl;
	std::cout << "Vehicle Odometer: " << _odometer << std::endl;
}

bool Vehicle::isAvailable() const {
	if (_status == "Available" && _maintenance_due == false) {
		std::cout << "Vehicle of Id " << _vehicle_id << " is Available for Rental!" << std::endl;
		return true;
	}
	else {
		std::cout << "Sorry! Vehicle of Id " << _vehicle_id << " is not Available for Rental!" << std::endl;
		return false;
	}

}

void Vehicle::markRented() {
	if (isAvailable()) {
		_status = "Rented";
		std::cout << "Vehicle of Id " << _vehicle_id << " has been Rented!" << std::endl;
	}
	else
		std::cout << "Vehicle of Id " << _vehicle_id << " is not available to rent." << std::endl;
}

void Vehicle::markReturned() {
	updateOdometer(); // the distance from the rental is recorded automatically when the vehicle is returned
	if (_maintenance_due)
		std::cout << "Vehicle needs maintenance and is not available yet.";
	else {
		_status = "Available";
		std::cout << "Vehicle of Id " << _vehicle_id << " has become Available!" << std::endl;
	}
}

std::string Vehicle::toDict() const {
	std::ostringstream oss;
	oss << _vehicle_id << ","
		<< _license_plate << ","
		<< _brand << ","
		<< _model << ","
		<< _vehicle_type << ","
		<< _year << ","
		<< _status << ","
		<< _odometer << ","
		<< (_maintenance_due ? 1 : 0) << ","
		<< _rate_per_day << ","
		<< _fuel_consumed << ","
		<< _dis_travelled;
	return oss.str();
}

void Vehicle::fromDict(const std::string& line) {
	std::stringstream ss(line);
	std::string token;
	int index = 0;

	while (std::getline(ss, token, ',')) {
		switch (index) {
		case 0: _vehicle_id = token; break;
		case 1: _license_plate = token; break;
		case 2: _brand = token; break;
		case 3: _model = token; break;
		case 4: _vehicle_type = token; break;
		case 5: _year = stoi(token); break;
		case 6: _status = token; break;
		case 7: _odometer = stod(token); break;
		case 8: _maintenance_due = (token == "1"); break;
		case 9: _rate_per_day = stod(token); break;
		case 10: _fuel_consumed = stod(token); break;
		case 11: _dis_travelled = stod(token); break;
		}
		index++;
	}
}
