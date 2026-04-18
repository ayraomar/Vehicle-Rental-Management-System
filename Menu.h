#ifndef MENU_H
#define MENU_H

#include <iostream>

class RentalSystem;

class MenuManager
{
private:
    RentalSystem* _rental_system;

    void _prompt_user();
    void _show_vehicle_menu();
    void _show_customer_menu();
    void _show_rental_menu();

public:
    MenuManager(RentalSystem* system);

    void show_main_menu();
};

#endif