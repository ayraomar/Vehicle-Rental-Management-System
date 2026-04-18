#ifndef RENTAL_SYSTEM_H
#define RENTAL_SYSTEM_H

#include "FileManager.h"
#include "Vehicle.h"
#include "Customer.h"
#include "RentalRecord.h"

#include <iostream>
#include <string>
#include <sstream>
#include <chrono>
#include <ctime>

class Vehicle;
class Customer;
class RentalRecord;
class FileManager;

class RentalSystem
{
private:
    Vehicle* _vehicles[100];
    Customer* _customers[100];
    RentalRecord* _rental_records[100];

    int _vehicle_count;
    int _customer_count;
    int _rental_count;

    FileManager* _file_manager;

    double _late_fee_rate;
    double _insurance_rate;

public:
    RentalSystem();

    void add_vehicle(Vehicle* vehicle);
    void add_customer(Customer* customer);

    void rent_vehicle(int customer_id, int vehicle_id, int days, bool insurance);
    void return_vehicle(int rental_id);

    void list_vehicles();
    void list_customers();
    void list_rentals();

    Vehicle* find_vehicle(int vehicle_id);
    Customer* find_customer(int customer_id);
    RentalRecord* find_rental(int rental_id);

    void save_data();
    void load_data();

    double _calculate_revenue();
    void _generate_reports();
    ~RentalSystem();
};

#endif