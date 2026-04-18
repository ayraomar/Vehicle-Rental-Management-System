#include "Customer.h"
#include <sstream>
#include <stdexcept>
#include <algorithm> // For std::replace

// Simple stub for RentalRecord (assuming it has get_id())
// In a full project, you would include "RentalRecord.h"
class RentalRecord
{
public:
    int get_id() const { return 0; }
    // Add a default constructor for safety
    RentalRecord() = default;
};

// Helper function to safely read a segment from a stringstream
// Handles the case where the stream ends early
bool static get_segment(std::stringstream& ss, std::string& segment) {
    if (std::getline(ss, segment, ',')) {
        return true;
    }
    // If getline fails, check if we reached EOF or failed for another reason
    return !ss.eof() && !ss.fail();
}

// --- Constructors ---

Customer::Customer()
{
    _customer_id = 0;
    _name = "";
    _phone = "";
    _email = "";
    _license_number = 0;

    _rental_count = 0;
    _loyalty_points = 0;
    _blacklisted = false;
    _current_rental_id = -1;

    for (int i = 0; i < MAX_RENTALS; i++)
        _rental_history_ptrs[i] = nullptr;
}

Customer::Customer(int id, std::string name, std::string phone, std::string email, long license)
{
    _customer_id = id;
    _name = name;
    _phone = phone;
    _email = email;
    _license_number = license;

    _rental_count = 0;
    _loyalty_points = 0;
    _blacklisted = false;
    _current_rental_id = -1;

    for (int i = 0; i < MAX_RENTALS; i++)
        _rental_history_ptrs[i] = nullptr;
}

// --- Serialization / Deserialization (CSV String-Based) ---

std::string Customer::toDict() const
{
    std::stringstream ss;

    // IMPORTANT: Escape/replace commas in string fields to prevent CSV parsing issues.
    // Since names/emails are unlikely to contain commas, we'll replace them with '|' for simplicity.
    std::string name_clean = _name;
    std::replace(name_clean.begin(), name_clean.end(), ',', '|');

    std::string email_clean = _email;
    std::replace(email_clean.begin(), email_clean.end(), ',', '|');

    // CSV format: ID,Name,Phone,Email,License,Loyalty,Blacklisted(0/1),CurrentRentalID
    ss << _customer_id << ","
        << name_clean << ","
        << _phone << ","
        << email_clean << ","
        << _license_number << ","
        << _loyalty_points << ","
        << (_blacklisted ? 1 : 0) << ","
        << _current_rental_id;

    return ss.str();
}

void Customer::fromDict(const std::string& line)
{
    std::stringstream ss(line);
    std::string segment;

    try {
        // 1. Customer ID (int)
        if (!get_segment(ss, segment)) return;
        _customer_id = std::stoi(segment);

        // 2. Name (string) - Remember to replace the delimiter used for escaping
        if (!get_segment(ss, _name)) return;
        std::replace(_name.begin(), _name.end(), '|', ',');

        // 3. Phone (string)
        if (!get_segment(ss, _phone)) return;

        // 4. Email (string) - Remember to replace the delimiter used for escaping
        if (!get_segment(ss, _email)) return;
        std::replace(_email.begin(), _email.end(), '|', ',');

        // 5. License Number (long)
        if (!get_segment(ss, segment)) return;
        _license_number = std::stol(segment);

        // 6. Loyalty Points (int)
        if (!get_segment(ss, segment)) return;
        _loyalty_points = std::stoi(segment);

        // 7. Blacklisted (bool: 0/1)
        if (!get_segment(ss, segment)) return;
        _blacklisted = (std::stoi(segment) != 0);

        // 8. Current Rental ID (int)
        if (!get_segment(ss, segment)) return;
        _current_rental_id = std::stoi(segment);

    }
    catch (const std::exception& e) {
        // Handle potential conversion errors (e.g., invalid data in file)
        std::cerr << "[ERROR] Failed to load Customer from CSV line: " << e.what() << " - Line: " << line << std::endl;
        // Reset or keep defaults if loading failed
        Customer();
    }

    // Reset rental history, as pointers must be re-established by the system manager
    _rental_count = 0;
    for (int i = 0; i < MAX_RENTALS; i++)
        _rental_history_ptrs[i] = nullptr;
}

// --- Other Methods (Same as before) ---

void Customer::display_info() const
{
    std::cout << "Customer ID: " << _customer_id << std::endl;
    std::cout << "Name: " << _name << std::endl;
    std::cout << "Phone: " << _phone << std::endl;
    std::cout << "Email: " << _email << std::endl;
    std::cout << "License Number: " << _license_number << std::endl;
    std::cout << "Loyalty Points: " << _loyalty_points << std::endl;
    std::cout << "Blacklisted: " << (_blacklisted ? "Yes" : "No") << std::endl;

    if (_current_rental_id == -1)
        std::cout << "Current Rental ID: None" << std::endl;
    else
        std::cout << "Current Rental ID: " << _current_rental_id << std::endl;

    std::cout << "Total Rentals: " << _rental_count << std::endl;
}

void Customer::update_rental(RentalRecord* record_ptr)
{
    if (record_ptr == nullptr) return;

    if (_rental_count < MAX_RENTALS)
    {
        _rental_history_ptrs[_rental_count++] = record_ptr;
        _current_rental_id = record_ptr->get_id();
    }
}

void Customer::complete_rental(int rental_id)
{
    if (_current_rental_id == rental_id)
    {
        _current_rental_id = -1;
    }
}

void Customer::add_loyalty_points(int points)
{
    _loyalty_points += points;
}

bool Customer::redeem_points(int points)
{
    if (_loyalty_points >= points)
    {
        _loyalty_points -= points;
        return true;
    }
    return false;
}