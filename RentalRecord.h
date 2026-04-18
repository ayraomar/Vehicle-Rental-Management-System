#ifndef RENTALRECORD_H
#define RENTALRECORD_H

#include <string>
#include <chrono>

class Customer; // Forward declaration

class RentalRecord {
protected:
    int _rental_id;
    int _vehicle_id;
    int _customer_id;

    std::chrono::system_clock::time_point _start_time;
    std::chrono::system_clock::time_point _expected_return_time;
    std::chrono::system_clock::time_point _actual_return_time;

    int _rental_duration_days; // planned duration
    double _baseCost;
    double _late_fee;
    double _insurance_cost;
    double _loyaltyDiscount;
    double _total_cost;

    bool _status; // true = active, false = closed

    int _calculate_duration_days() const;

public:
    RentalRecord();
    RentalRecord(int rental_id, int vehicle_id, int customer_id,
        const std::chrono::system_clock::time_point& start_time,
        const std::chrono::system_clock::time_point& expected_return_time,
        double insurance_cost);

    void start_rental(int rental_id, int vehicle_id, int customer_id,
        const std::chrono::system_clock::time_point& start_time,
        const std::chrono::system_clock::time_point& expected_return_time,
        double insurance_cost);

    void close_rental(double rate, const std::chrono::system_clock::time_point& return_time);

    double calculate_base_cost(double rate);
    double calculate_late_fee(double rate);
    double calculate_loyalty_discount(const Customer& customer);
    double calculate_total_cost();

    std::string to_dict() const;  // serialize to string
    void from_dict(const std::string& line); // deserialize from string

    double get_base_cost() const;
    double get_late_fee() const;
    double get_insurance_cost() const;
    double get_loyalty_discount() const;
    double get_total_cost() const;
    int Get_id() const;
    bool is_active() const;
};

#endif