#include "booking.hpp"
TOY PK 39 TEST
#include <iostream>

#include "input.hpp"

// Programmer(s): [YOUR NAMES HERE]
// Purpose: Returns true if nobody has booked this court + slot + date.
bool isSlotAvailable(const std::vector<Reservation>& reservations,
                     const std::string& court, const std::string& slot,
                     const std::string& date) {
    for (size_t i = 0; i < reservations.size(); i++) {
        if (reservations[i].court == court &&
            reservations[i].slot == slot &&
            reservations[i].date == date) {
            return false;
        }
    }
    return true;
}

// Programmer(s): [YOUR NAMES HERE]
// Purpose: Shows the numbered list of courts and returns the NAME of the
//          court the user picks.
std::string selectCourt(const BookingData& data) {
    int total = static_cast<int>(data.courts.size());

    std::cout << "\nAvailable courts:\n";
    for (int i = 0; i < total; i++) {
        std::cout << "  " << (i + 1) << ". " << data.courts[i] << "\n";
    }

    int choice = getValidInt("Choose a court (1-" + std::to_string(total) + "): ", 1, total);
    return data.courts[choice - 1];
}

// Programmer(s): [YOUR NAMES HERE]
// Purpose: Shows every time slot for the court and date (marking booked
//          ones) and returns the LABEL of a free slot the user picks.
//          Returns an empty string if the court is fully booked.
std::string selectTimeSlot(const BookingData& data, const std::string& court, const std::string& date) {
    int total = static_cast<int>(data.slots.size());
    int freeCount = 0;

    std::cout << "\nTime slots for " << court << " on " << date << ":\n";
    for (int i = 0; i < total; i++) {
        std::cout << "  " << (i + 1) << ". " << data.slots[i];
        if (isSlotAvailable(data.reservations, court, data.slots[i], date)) {
            freeCount++;
        } else {
            std::cout << "  [BOOKED]";
        }
        std::cout << "\n";
    }

    if (freeCount == 0) {
        std::cout << "Sorry, this court is fully booked on that date.\n";
        return "";
    }

    while (true) {
        int choice = getValidInt("Choose a slot (1-" + std::to_string(total) + "): ", 1, total);
        if (isSlotAvailable(data.reservations, court, data.slots[choice - 1], date)) {
            return data.slots[choice - 1];
        }
        std::cout << "That slot is already booked. Please choose another one.\n";
    }
}

// Programmer(s): [YOUR NAMES HERE]
// Purpose: Guides the user through making one new reservation and adds it
//          to the list.
void makeReservation(BookingData& data) {
    std::cout << "\n--- Make a Reservation ---\n";

    std::string court = selectCourt(data);
    std::string date = getValidDate("Enter date (DD/MM/YYYY): ");
    std::string slot = selectTimeSlot(data, court, date);

    if (slot.empty()) {
        return;  // fully booked, go back to the menu
    }

    Reservation r;
    r.name = getValidName("Enter your name: ");
    r.court = court;
    r.slot = slot;
    r.date = date;
    data.reservations.push_back(r);

    std::cout << "\nReservation confirmed!\n";
    std::cout << r.name << " | " << r.court << " | " << r.date << " | " << r.slot << "\n";
}
