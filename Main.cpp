#include <iostream>
#include "RentalSystem.h"
#include "Menu.h"
#include "Car.h"
#include "Bike.h"
#include "Truck.h"
#include "Bus.h"
#include "Customer.h"

int main() {
    RentalSystem system;
    // --- Create a Car ---
    // Format: ID,Plate,Brand,Model,Type,Year,Status,Odo,Maint,Rate,Fuel,Dist, Doors,Seats,Fuel,Trans
    std::string carCSV = "101,LHR-123,Toyota,Corolla,Car,2022,Available,5000,0,5000.0,0,0,4,5,Petrol,Auto";
    Car* c = new Car();
    c->fromDict(carCSV);
    system.add_vehicle(c);

    // --- Create a Bike ---
    // Format: ID,Plate,Brand,Model,Type,Year,Status,Odo,Maint,Rate,Fuel,Dist, Type,Capacity
    std::string bikeCSV = "102,KHI-777,Yamaha,YBR,Bike,2023,Available,1500,0,1500.0,0,0,Sport,125.0";
    Bike* b = new Bike();
    b->fromDict(bikeCSV);
    system.add_vehicle(b);

    // --- Create a Customer ---
    // Using the constructor directly since it is available
    Customer* cust = new Customer(1, "Alice Smith", "0300-1234567", "alice@test.com", 99999);
    system.add_customer(cust);

    std::cout << "[Main] Dummy data loaded. Starting Menu...\n";

    MenuManager menu(&system);

    menu.show_main_menu();

    return 0;
}