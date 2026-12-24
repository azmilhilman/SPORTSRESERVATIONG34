#include "menu.hpp"

#include <iostream>

#include "booking.hpp"
#include "input.hpp"
#include "manage.hpp"
#include "storage.hpp"

// Programmer(s): [YOUR NAMES HERE]
// Purpose: Prints the title and the main menu options.
void displayMenu() {
    std::cout << "\n****************************************\n";
    std::cout << "     SPORTS RESERVATION SYSTEM\n";
    std::cout << "****************************************\n";
    std::cout << "1. Make a reservation\n";
    std::cout << "2. View all reservations\n";
    std::cout << "3. Cancel a reservation\n";
    std::cout << "4. Save and exit\n";
    std::cout << "----------------------------------------\n";
}

// Programmer(s): [YOUR NAMES HERE]
// Purpose: Repeats the menu until the user exits, and calls the function
//          for each choice. Saves the data after every change.
void runMenuLoop(BookingData& data) {
    bool running = true;

    while (running) {
        displayMenu();
        int choice = getValidInt("Enter your choice (1-4): ", 1, 4);

        switch (choice) {
            case 1:
                makeReservation(data);
                saveData(data);
                break;
            case 2:
                viewReservations(data);
                break;
            case 3:
                cancelReservation(data);
                saveData(data);
                break;
            case 4:
                running = false;
                break;
        }
    }
    std::cout << "\nThank you for using the Sports Reservation System. Goodbye!\n";
}
