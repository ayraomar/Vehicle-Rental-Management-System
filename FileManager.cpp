#include "FileManager.h"

FileManager::FileManager()
{
    _vehicle_file = "vehicles.txt";
    _customer_file = "customers.txt";
    _rental_file = "rentals.txt";
}

bool FileManager::_validate_path() {
    return true;
}

void FileManager::save_vehicles(Vehicle* list[], int count) const {
    std::ofstream file(_vehicle_file);
    if (!file.is_open()) return;
    for (int i = 0; i < count; i++) {
        if (list[i]) file << list[i]->toDict() << "\n";
    }
    file.close();
    std::cout << "[FileManager] Vehicles saved.\n";
}

void FileManager::save_customers(Customer* list[], int count) const {
    std::ofstream file(_customer_file);
    if (!file.is_open()) return;
    for (int i = 0; i < count; i++) {
        if (list[i]) file << list[i]->toDict() << "\n";
    }
    file.close();
    std::cout << "[FileManager] Customers saved.\n";
}

void FileManager::save_rentals(RentalRecord* list[], int count) const {
    std::ofstream file(_rental_file);
    if (!file.is_open()) return;
    for (int i = 0; i < count; i++) {
        if (list[i]) file << list[i]->to_dict() << "\n";
    }
    file.close();
    std::cout << "[FileManager] Rentals saved.\n";
}

void FileManager::load_vehicles(Vehicle* list[], int& count) const {
    std::ifstream file(_vehicle_file);
    if (!file.is_open()) return;
    std::string line;
    count = 0;
    while (getline(file, line) && count < 100) {
        std::stringstream ss(line);
        std::string token, type;
        int idx = 0;
        // Check 5th element for type
        while (getline(ss, token, ',') && idx <= 4) {
            if (idx == 4) type = token;
            idx++;
        }

        Vehicle* v = nullptr;
        if (type == "Car") v = new Car();
        else if (type == "Bike") v = new Bike();
        else if (type == "Truck") v = new Truck();
        else if (type == "Bus") v = new Bus();
        else v = new Vehicle();

        v->fromDict(line);
        list[count++] = v;
    }
    file.close();
    std::cout << "[FileManager] Vehicles loaded.\n";
}

void FileManager::load_customers(Customer* list[], int& count) const {
    std::ifstream file(_customer_file);
    if (!file.is_open()) return;
    std::string line;
    count = 0;
    while (getline(file, line) && count < 100) {
        Customer* c = new Customer();
        c->fromDict(line);
        list[count++] = c;
    }
    file.close();
    std::cout << "[FileManager] Customers loaded.\n";
}

void FileManager::load_rentals(RentalRecord* list[], int& count) const {
    std::ifstream file(_rental_file);
    if (!file.is_open()) return;
    std::string line;
    count = 0;
    while (getline(file, line) && count < 100) {
        // Using the default constructor available in your new code
        RentalRecord* r = new RentalRecord();
        r->from_dict(line);
        list[count++] = r;
    }
    file.close();
    std::cout << "[FileManager] Rentals loaded.\n";
}