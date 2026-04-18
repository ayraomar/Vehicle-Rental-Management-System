#include "RentalSystem.h"


// === HELPER FUNCTIONS ===
// Parsing to_dict() to access protected members (vehicle_id, customer_id, status)
// New to_dict format: id, vehicle_id, customer_id, start_time, expected, actual, duration, ... status

int static get_record_vehicle_id(const RentalRecord* r) {
    if (!r) return -1;
    std::stringstream ss(r->to_dict());
    std::string segment;
    int idx = 0;
    while (getline(ss, segment, ',')) {
        if (idx == 1) return stoi(segment); // Index 1 is vehicle_id
        idx++;
    }
    return -1;
}

int static get_record_customer_id(const RentalRecord* r) {
    if (!r) return -1;
    std::stringstream ss(r->to_dict());
    std::string segment;
    int idx = 0;
    while (getline(ss, segment, ',')) {
        if (idx == 2) return stoi(segment); // Index 2 is customer_id
        idx++;
    }
    return -1;
}

bool static is_record_active(const RentalRecord* r) {
    if (!r) return false;
    std::stringstream ss(r->to_dict());
    std::string segment;
    int idx = 0;
    // Status is the last element (Index 12)
    while (getline(ss, segment, ',')) {
        if (idx == 12) return (segment == "1");
        idx++;
    }
    return false;
}

// === RENTAL SYSTEM IMPLEMENTATION ===

RentalSystem::RentalSystem()
{
    _vehicle_count = 0;
    _customer_count = 0;
    _rental_count = 0;

    // Initialize arrays
    for (int i = 0; i < 100; i++) {
        _vehicles[i] = nullptr;
        _customers[i] = nullptr;
        _rental_records[i] = nullptr;
    }

    _file_manager = new FileManager();
    _late_fee_rate = 50.0;
    _insurance_rate = 20.0;
    std::cout << "[System] RentalSystem Initialized.\n";
}

RentalSystem::~RentalSystem() {
    delete _file_manager;
    // Note: Array objects are not deleted here to match snippet style, 
    // but should be deleted in a real application.
}

// RentalSystem.cpp (REQUIRED ASSUMED FIX)

void RentalSystem::add_vehicle(Vehicle* vehicle) {
    if (_vehicle_count < 100) {
        _vehicles[_vehicle_count++] = vehicle;
        std::cout << "[System] Vehicle " << vehicle->get_vehicle_id() << " added.\n";
    }
    else {
        std::cout << "[System] Cannot add vehicle: array limit reached.\n";
        delete vehicle; // Prevent memory leak
    }
}
void RentalSystem::add_customer(Customer* customer) {
    if (_customer_count < 100) {
        _customers[_customer_count++] = customer;
        std::cout << "Customer added successfully.\n";
    }
    else {
        std::cout << "Customer storage full.\n";
    }
}

void RentalSystem::rent_vehicle(int customer_id, int vehicle_id, int days, bool insurance)
{
    Customer* cust = find_customer(customer_id);
    Vehicle* veh = find_vehicle(vehicle_id);

    if (!cust) { std::cout << "Error: Customer not found.\n"; return; }
    if (!veh) { std::cout << "Error: Vehicle not found.\n"; return; }
    if (!veh->isAvailable()) { std::cout << "Error: Vehicle not available.\n"; return; }

    int rental_id = _rental_count + 1;

    // === CHRONO TIME CALCULATION ===
    auto start_time = std::chrono::system_clock::now();
    // Calculate expected return (start + days * 24 hours)
    auto expected_return_time = start_time + std::chrono::hours(days * 24);

    double ins_cost = insurance ? (_insurance_rate * days) : 0.0;

    // Create new record with Chrono types
    RentalRecord* r = new RentalRecord(
        rental_id,
        vehicle_id,
        customer_id,
        start_time,
        expected_return_time,
        ins_cost
    );

    if (_rental_count < 100) {
        _rental_records[_rental_count++] = r;
        veh->markRented();
        cust->update_rental(r);
        std::cout << "Rental created! ID: " << rental_id << std::endl;
    }
    else {
        std::cout << "Error: Rental System Full.\n";
        delete r;
    }
}

void RentalSystem::return_vehicle(int rental_id)
{
    RentalRecord* r = find_rental(rental_id);

    if (!r) { std::cout << "Error: Rental not found.\n"; return; }

    if (!is_record_active(r)) { std::cout << "Error: Rental is already closed.\n"; return; }

    // Retrieve info via helpers
    int vid = get_record_vehicle_id(r);
    int cid = get_record_customer_id(r);

    Vehicle* v = find_vehicle(vid);
    Customer* c = find_customer(cid);

    double rate = 0;
    if (v) {
        rate = v->get_rate_per_day();
        v->markReturned();
    }
    else {
        rate = 50.0;
    }

    // === LOYALTY CALCULATION ===
    // We must calculate loyalty discount BEFORE closing the rental
    if (c) {
        r->calculate_loyalty_discount(*c);
    }

    // === CLOSE RENTAL WITH CURRENT TIME ===
    auto return_time = std::chrono::system_clock::now();

    r->close_rental(rate, return_time);

    std::cout << "Vehicle Returned.\n";
    std::cout << "Total Cost: " << r->calculate_total_cost() << std::endl;

    if (c) {
        c->complete_rental(rental_id);
        c->add_loyalty_points(10); // Reward points
        std::cout << "Customer points updated.\n";
    }
}

void RentalSystem::list_vehicles() {
    std::cout << "\n--- Vehicles ---\n";
    for (int i = 0; i < _vehicle_count; i++) {
        if (_vehicles[i]) _vehicles[i]->displayInfo();
    }
}

void RentalSystem::list_customers() {
    std::cout << "\n--- Customers ---\n";
    for (int i = 0; i < _customer_count; i++) {
        if (_customers[i]) _customers[i]->display_info();
    }
}

void RentalSystem::list_rentals() {
    std::cout << "\n--- Rentals ---\n";
    for (int i = 0; i < _rental_count; i++) {
        if (_rental_records[i]) std::cout << _rental_records[i]->to_dict() << std::endl;
    }
}

Vehicle* RentalSystem::find_vehicle(int vehicle_id) {
    std::string search_id = std::to_string(vehicle_id);
    for (int i = 0; i < _vehicle_count; i++) {
        // Safe check for vehicle existence
        if (_vehicles[i]) {
            // Assuming toDict contains ID at start, simple hack if getters missing
            if (_vehicles[i]->toDict().find(search_id) == 0) return _vehicles[i];
        }
    }
    return nullptr;
}

Customer* RentalSystem::find_customer(int customer_id) {
    for (int i = 0; i < _customer_count; i++) {
        if (_customers[i] && _customers[i]->get_customer_id() == customer_id) return _customers[i];
    }
    return nullptr;
}

RentalRecord* RentalSystem::find_rental(int rental_id) {
    for (int i = 0; i < _rental_count; i++) {
        // Using get_id() from the new RentalRecord class
        if (_rental_records[i] && _rental_records[i]->Get_id() == rental_id) return _rental_records[i];
    }
    return nullptr;
}

void RentalSystem::save_data() {
    _file_manager->save_vehicles(_vehicles, _vehicle_count);
    _file_manager->save_customers(_customers, _customer_count);
    _file_manager->save_rentals(_rental_records, _rental_count);
}

void RentalSystem::load_data() {
    _file_manager->load_vehicles(_vehicles, _vehicle_count);
    _file_manager->load_customers(_customers, _customer_count);
    _file_manager->load_rentals(_rental_records, _rental_count);
}

double RentalSystem::_calculate_revenue() {
    double total = 0;
    for (int i = 0; i < _rental_count; i++) {
        if (_rental_records[i]) total += _rental_records[i]->calculate_total_cost();
    }
    return total;
}

void RentalSystem::_generate_reports() {
    std::cout << "Total Rentals: " << _rental_count << std::endl;
    std::cout << "Total Revenue: " << _calculate_revenue() << std::endl;
}