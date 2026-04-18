#include "Menu.h"
#include "RentalSystem.h"
#include "Customer.h"
#include "Car.h"
#include "Bike.h"
#include "Truck.h"
#include "Bus.h"


MenuManager::MenuManager(RentalSystem* system) {
    _rental_system = system;
}


std::string _get_base_vehicle_input() {
    std::string id, plate, brand, model, type, rateStr;
    int year;
    double rate;

    // Clear buffer if needed, though std::cin >> is used elsewhere
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Enter Vehicle ID (string): ";
    std::getline(std::cin, id);
    std::cout << "Enter License Plate: ";
    std::getline(std::cin, plate);
    std::cout << "Enter Brand: ";
    std::getline(std::cin, brand);
    std::cout << "Enter Model: ";
    std::getline(std::cin, model);
    std::cout << "Enter Year: ";
    std::cin >> year;
    std::cout << "Enter Rate Per Day: ";
    std::cin >> rate;

    // Clear buffer again before returning
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    // Return the base CSV part: ID,Plate,Brand,Model,Type (placeholder),Year,Status(Available),Odo(0),Maint(0),Rate,Fuel(0),Dist(0)
    // We will inject the correct 'Type' token later.
    std::stringstream ss;
    ss << id << "," << plate << "," << brand << "," << model << ","
        << "TEMP" << "," << year << "," << "Available" << "," << 0.0 << ","
        << 0 << "," << rate << "," << 0.0 << "," << 0.0;

    return ss.str();
}



void MenuManager::show_main_menu() {
    int choice;
    do {
        std::cout << "\n=== RENTAL SYSTEM ===\n";
        std::cout << "1. Manage Vehicles\n";
        std::cout << "2. Manage Customers\n";
        std::cout << "3. Manage Rentals\n";
        std::cout << "4. Data Persistence\n";
        std::cout << "0. Exit\n";
        std::cout << "Choice: ";
        std::cin >> choice;

        switch (choice) {
        case 1: _show_vehicle_menu(); break;
        case 2: _show_customer_menu(); break;
        case 3: _show_rental_menu(); break;
        case 4:
            std::cout << "1. Save 2. Load: ";
            int sub; std::cin >> sub;
            if (sub == 1) _rental_system->save_data();
            else _rental_system->load_data();
            break;
        case 0: std::cout << "Goodbye.\n"; break;
        default: std::cout << "Invalid.\n";
        }
    } while (choice != 0);
}

void MenuManager::_show_vehicle_menu() {

    std::cout << "\n=== VEHICLE MANAGEMENT ===\n";
    std::cout << "1. Add Car\n";
    std::cout << "2. Add Bike\n";
    std::cout << "3. Add Truck\n";
    std::cout << "4. Add Bus\n";
    std::cout << "5. List Vehicles\n";
    std::cout << "Choice: ";
    int c;
    std::cin >> c;

    if (c == 5) {
        _rental_system->list_vehicles();
        return;
    }

    if (c < 1 || c > 4) {
        std::cout << "Invalid choice.\n";
        return;
    }

    // Get the base attributes first
    std::string baseCSV = _get_base_vehicle_input();
    std::string specificCSV;
    Vehicle* v = nullptr;

    if (c == 1) { // Add Car
        v = new Car();
        std::string fuel, trans;
        int doors, seats;

        std::cout << "Enter Number of Doors: "; std::cin >> doors;
        std::cout << "Enter Seat Count: "; std::cin >> seats;
        std::cout << "Enter Fuel Type (Petrol/Diesel): "; std::cin >> fuel;
        std::cout << "Enter Transmission (Auto/Manual): "; std::cin >> trans;

        specificCSV = "," + std::to_string(doors) + "," + std::to_string(seats) + "," + fuel + "," + trans;
        baseCSV.replace(baseCSV.find("TEMP"), 4, "Car");
    }
    else if (c == 2) { // Add Bike
        v = new Bike();
        std::string type;
        double capacity;

        std::cout << "Enter Bike Type (Sport/Cruiser): "; std::cin >> type;
        std::cout << "Enter Engine Capacity (cc): "; std::cin >> capacity;

        specificCSV = "," + type + "," + std::to_string(capacity);
        baseCSV.replace(baseCSV.find("TEMP"), 4, "Bike");
    }
    // FIX 1: Add Truck and Bus logic
    else if (c == 3) { // Add Truck
        v = new Truck();
        int cargo, axles;
        int isHeavy; // Using int for input 0/1

        std::cout << "Enter Cargo Capacity (kg): "; std::cin >> cargo;
        std::cout << "Enter Number of Axles: "; std::cin >> axles;
        std::cout << "Is this a heavy vehicle? (1=Yes, 0=No): "; std::cin >> isHeavy;

        specificCSV = "," + std::to_string(cargo) + "," + std::to_string(axles) + "," + std::to_string(isHeavy);
        baseCSV.replace(baseCSV.find("TEMP"), 4, "Truck");
    }
    else if (c == 4) { // Add Bus
        v = new Bus();
        int capacity;
        std::string route;

        std::cout << "Enter Passenger Capacity: "; std::cin >> capacity;
        std::cout << "Enter Route Type (City/Intercity): "; std::cin >> route;

        specificCSV = "," + std::to_string(capacity) + "," + route;
        baseCSV.replace(baseCSV.find("TEMP"), 4, "Bus");
    }

    // FIX 2: Correctly use fromDict to initialize the object
    if (v) {
        std::string fullCSV = baseCSV + specificCSV;
        v->fromDict(fullCSV);

        // This is a safety hack to ensure the vehicle type is set for the FileManager load logic
        // We set the correct _vehicle_type when calling fromDict via the base CSV, but 
        // derived classes don't explicitly set it. We rely on the `fromDict` to parse it.

        _rental_system->add_vehicle(v);
        std::cout << "\n✅ Vehicle added successfully!\n";
    }
    else {
        std::cout << "\n❌ Error creating vehicle.\n";
    }
}

// Menu.cpp

// ... existing code ...

void MenuManager::_show_customer_menu() {
    std::cout << "\n=== CUSTOMER MANAGEMENT ===\n";
    std::cout << "1. Add Customer\n";
    std::cout << "2. List Customers\n";
    std::cout << "Choice: ";
    int c;
    std::cin >> c;

    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Returning to main menu.\n";
        return;
    }

    if (c == 2) {
        _rental_system->list_customers();
    }
    else if (c == 1) {
        int id;
        std::string n, phone, email;
        long license;

        std::cout << "Enter Customer ID: ";
        std::cin >> id;

        // --- CRITICAL FIX HERE ---
        // Ignore any leftover characters (like the newline) after reading the ID.
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Enter Name: ";
        // Use getline to read the name completely, including spaces
        std::getline(std::cin, n);

        std::cout << "Enter Phone: ";
        std::getline(std::cin, phone);

        std::cout << "Enter Email: ";
        std::getline(std::cin, email);

        std::cout << "Enter License Number (long): ";
        std::cin >> license;

        // Simple constructor usage
        _rental_system->add_customer(new Customer(id, n, phone, email, license));
        std::cout << "\n✅ Customer added successfully!\n";
    }
    else {
        std::cout << "Invalid choice.\n";
    }
}

void MenuManager::_show_rental_menu() {
    std::cout << "1. Rent\n2. Return\n3. List\nChoice: ";
    int c; std::cin >> c;
    if (c == 3) {
        _rental_system->list_rentals();
    }
    else if (c == 1) {
        int cid, vid, days;
        std::cout << "Customer ID: "; std::cin >> cid;
        std::cout << "Vehicle ID: "; std::cin >> vid;
        std::cout << "Days: "; std::cin >> days;
        _rental_system->rent_vehicle(cid, vid, days, true);
    }
    else if (c == 2) {
        int rid;
        std::cout << "Rental ID: "; std::cin >> rid;
        _rental_system->return_vehicle(rid);
    }
}

void MenuManager::_prompt_user() {
    // Utility placeholder
}