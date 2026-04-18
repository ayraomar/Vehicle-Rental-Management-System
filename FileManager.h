#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include "Customer.h"
#include "RentalRecord.h"
#include "Car.h"
#include "Truck.h"
#include "Bike.h"
#include "Bus.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>

class Vehicle;
class Customer;
class RentalRecord;

class FileManager
{
private:
    std::string _vehicle_file;
    std::string _customer_file;
    std::string _rental_file;

    bool _validate_path();

public:
    FileManager();

    void save_vehicles(Vehicle* list[], int count) const;
    void save_customers(Customer* list[], int count) const;
    void save_rentals(RentalRecord* list[], int count) const;

    void load_vehicles(Vehicle* list[], int& count) const;
    void load_customers(Customer* list[], int& count) const;
    void load_rentals(RentalRecord* list[], int& count) const;
};

#endif