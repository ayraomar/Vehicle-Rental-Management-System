#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
#include <iostream>

// Forward declarations
class RentalRecord;

class Customer
{
private:
    int _customer_id;
    std::string _name;
    std::string _phone;
    std::string _email;
    long _license_number;

    static const int MAX_RENTALS = 100;

    // AGGREGATION
    RentalRecord* _rental_history_ptrs[MAX_RENTALS];
    int _rental_count;

    int _loyalty_points;
    bool _blacklisted;
    int _current_rental_id;

public:
    // Constructors
    Customer();
    Customer(int id, std::string name, std::string phone, std::string email, long license);

    // Serialization / Deserialization methods (CSV String-Based)

    /**
     * @brief Converts the object's state into a single CSV string for saving.
     * @return A string in CSV format (e.g., "ID,Name,Phone,Email,...").
     */
    std::string toDict() const;

    /**
     * @brief Populates the object's state from a single CSV string read from a file.
     * @param line The CSV string containing the object's data.
     */
    void fromDict(const std::string& line);

    // General methods
    void display_info() const;
    void update_rental(RentalRecord* record_ptr);
    void complete_rental(int rental_id);
    void add_loyalty_points(int points);
    bool redeem_points(int points);

    // Getters needed for initial manual FileManager implementation (or if needed elsewhere)
    int get_customer_id() const { return _customer_id; }
    std::string get_name() const { return _name; }
    long get_license_number() const { return _license_number; }
    int get_loyalty_points() const { return _loyalty_points; }
};

#endif // CUSTOMER_H