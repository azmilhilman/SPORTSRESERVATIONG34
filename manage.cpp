#include "manage.hpp"
#include <iomanip>
#include <iostream>
#include "input.hpp"

// Programmer(s): [YOUR NAMES HERE]
// Purpose: Prints every reservation as a numbered table.
void viewReservations(const BookingData& data) {
    std::cout << "\n--- All Reservations ---\n";

    if (data.reservations.empty()) {
        std::cout << "No reservations yet.\n";
        return;
    }

    std::cout << std::left << std::setw(5) << "No."
              << std::setw(32) << "Name"
              << std::setw(22) << "Court"
              << std::setw(13) << "Date"
              << "Time\n";
    std::cout << std::string(86, '-') << "\n";

    for (size_t i = 0; i < data.reservations.size(); i++) {
        const Reservation& r = data.reservations[i];
        std::cout << std::left << std::setw(5) << (i + 1)
                  << std::setw(32) << r.name
                  << std::setw(22) << r.court
                  << std::setw(13) << r.date
                  << r.slot << "\n";
    }
}

// Programmer(s): [YOUR NAMES HERE]
// Purpose: Lets the user pick a reservation by its number and cancels it
//          after asking for confirmation.
void cancelReservation(BookingData& data) {
    if (data.reservations.empty()) {
        std::cout << "\nThere is nothing to cancel.\n";
        return;
    }

    viewReservations(data);

    int total = static_cast<int>(data.reservations.size());
    int choice = getValidInt("Enter the number to cancel (0 to go back): ", 0, total);
    if (choice == 0) {
        return;
    }

    // Numbers shown to the user start at 1, but the vector starts at 0
    const Reservation& r = data.reservations[choice - 1];
    std::cout << "You selected: " << r.name << " | " << r.court << " | "
              << r.date << " | " << r.slot << "\n";

    if (getValidInt("Cancel this reservation? (1 = yes, 0 = no): ", 0, 1) == 0) {
        std::cout << "Cancellation aborted. Nothing was changed.\n";
        return;
    }

    data.reservations.erase(data.reservations.begin() + (choice - 1));
    std::cout << "Reservation cancelled.\n";
}
