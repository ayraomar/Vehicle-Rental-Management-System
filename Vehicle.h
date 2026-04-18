#ifndef VEHICLE_H
#define VEHICLE_H
#include <iostream>
#include <string>

class Vehicle {
private:
    std::string _vehicle_id;
    std::string _license_plate;

protected:
    double _rate_per_day = 0;
    double _odometer = 0;
    bool _maintenance_due = false;
    double _fuel_consumed = 0;
    double _dis_travelled = 0;
    std::string _status;

    void updateOdometer();
    void scheduleMaintenance();

public:
    std::string _brand;
    std::string _model;
    std::string _vehicle_type;
    int _year = 0;

    // --- CONSTRUCTORS ---
    Vehicle();
    Vehicle(std::string id, std::string plate, std::string brand, std::string model, int year, double rate);

    // --- CRITICAL: VIRTUAL DESTRUCTOR ---
    virtual ~Vehicle() {}

    // --- CRITICAL: VIRTUAL METHODS ---
    // 'virtual' allows the specific Car/Bike versions to be called even from a Vehicle pointer
    virtual void displayInfo() const;
    virtual std::string toDict() const;
    virtual void fromDict(const std::string& line);

    // --- OPERATIONAL METHODS ---
    bool isAvailable() const;
    void markRented();
    void markReturned();

    // --- GETTERS NEEDED FOR RENTAL SYSTEM ---
    std::string get_vehicle_id() const { return _vehicle_id; }
    double get_rate_per_day() const { return _rate_per_day; }
    std::string get_status() const { return _status; }

    // --- SETTERS (Basic examples) ---
    void set_rate(double rate) { _rate_per_day = rate; }
    void set_id(std::string id) { _vehicle_id = id; }
};

#endif