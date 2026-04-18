#include "RentalRecord.h"
#include "Customer.h"
#include <iostream>
#include <sstream>
#include <cmath>
#include <iomanip>
#include <ctime>

RentalRecord::RentalRecord()
    : _rental_id(0), _vehicle_id(0), _customer_id(0),
    _baseCost(0), _late_fee(0), _insurance_cost(0), _loyaltyDiscount(0), _total_cost(0),
    _status(true), _rental_duration_days(0) {
}

RentalRecord::RentalRecord(int rental_id, int vehicle_id, int customer_id,
    const std::chrono::system_clock::time_point& start_time,
    const std::chrono::system_clock::time_point& expected_return_time,
    double insurance_cost)
    : _rental_id(rental_id), _vehicle_id(vehicle_id), _customer_id(customer_id),
    _start_time(start_time), _expected_return_time(expected_return_time),
    _insurance_cost(insurance_cost), _late_fee(0), _baseCost(0),
    _loyaltyDiscount(0), _total_cost(0), _status(true) {
    _rental_duration_days = _calculate_duration_days();
    _actual_return_time = start_time; // placeholder
}

// Calculate duration between start and expected return
int RentalRecord::_calculate_duration_days() const {
    auto duration = std::chrono::duration_cast<std::chrono::hours>(_expected_return_time - _start_time).count();
    return static_cast<int>(std::ceil(duration / 24.0));
}

void RentalRecord::start_rental(int rental_id, int vehicle_id, int customer_id,
    const std::chrono::system_clock::time_point& start_time,
    const std::chrono::system_clock::time_point& expected_return_time,
    double insurance_cost) {
    _rental_id = rental_id;
    _vehicle_id = vehicle_id;
    _customer_id = customer_id;
    _start_time = start_time;
    _expected_return_time = expected_return_time;
    _insurance_cost = insurance_cost;
    _status = true;
    _late_fee = 0;
    _baseCost = 0;
    _loyaltyDiscount = 0;
    _total_cost = 0;
    _rental_duration_days = _calculate_duration_days();
    _actual_return_time = start_time; // placeholder
}

void RentalRecord::close_rental(double rate, const std::chrono::system_clock::time_point& return_time) {
    _actual_return_time = return_time;
    _rental_duration_days = _calculate_duration_days();
    calculate_base_cost(rate);
    calculate_late_fee(rate);
    calculate_total_cost();
    _status = false;
}

double RentalRecord::calculate_base_cost(double rate) {
    _baseCost = rate + (_rental_duration_days * rate); // initial fee + per-day
    return _baseCost;
}

double RentalRecord::calculate_late_fee(double rate) {
    double late_days = std::chrono::duration_cast<std::chrono::hours>(_actual_return_time - _expected_return_time).count() / 24.0;
    if (late_days <= 0) _late_fee = 0;
    else _late_fee = late_days * rate;
    return _late_fee;
}

double RentalRecord::calculate_loyalty_discount(const Customer& customer) {
    int points = customer.get_loyalty_points();
    _loyaltyDiscount = points / 20.0;
    if (_loyaltyDiscount > _baseCost) _loyaltyDiscount = _baseCost;
    return _loyaltyDiscount;
}

double RentalRecord::calculate_total_cost() {
    _total_cost = _baseCost + _late_fee + _insurance_cost - _loyaltyDiscount;
    return _total_cost;
}

int RentalRecord::Get_id() const {
    return _rental_id;
}

double RentalRecord::get_base_cost() const {
    return _baseCost;
}

double RentalRecord::get_late_fee() const {
    return _late_fee;
}

double RentalRecord::get_insurance_cost() const {
    return _insurance_cost;
}

double RentalRecord::get_loyalty_discount() const {
    return _loyaltyDiscount;
}

double RentalRecord::get_total_cost() const {
    return _total_cost;
}

bool RentalRecord::is_active() const {
    return _status;
}

// Serialize timestamps as time_t (seconds since epoch)
std::string RentalRecord::to_dict() const {
    std::ostringstream oss;
    oss << _rental_id << ","
        << _vehicle_id << ","
        << _customer_id << ","
        << std::chrono::system_clock::to_time_t(_start_time) << ","
        << std::chrono::system_clock::to_time_t(_expected_return_time) << ","
        << std::chrono::system_clock::to_time_t(_actual_return_time) << ","
        << _rental_duration_days << ","
        << _baseCost << ","
        << _late_fee << ","
        << _insurance_cost << ","
        << _loyaltyDiscount << ","
        << _total_cost << ","
        << (_status ? 1 : 0);
    return oss.str();
}

void RentalRecord::from_dict(const std::string& line) {
    std::stringstream ss(line);
    std::string token;
    int index = 0;

    while (std::getline(ss, token, ',')) {
        switch (index) {
        case 0: _rental_id = std::stoi(token); break;
        case 1: _vehicle_id = std::stoi(token); break;
        case 2: _customer_id = std::stoi(token); break;
        case 3: _start_time = std::chrono::system_clock::from_time_t(std::stoll(token)); break;
        case 4: _expected_return_time = std::chrono::system_clock::from_time_t(std::stoll(token)); break;
        case 5: _actual_return_time = std::chrono::system_clock::from_time_t(std::stoll(token)); break;
        case 6: _rental_duration_days = std::stoi(token); break;
        case 7: _baseCost = std::stod(token); break;
        case 8: _late_fee = std::stod(token); break;
        case 9: _insurance_cost = std::stod(token); break;
        case 10: _loyaltyDiscount = std::stod(token); break;
        case 11: _total_cost = std::stod(token); break;
        case 12: _status = (token == "1"); break;
        }
        index++;
    }
}