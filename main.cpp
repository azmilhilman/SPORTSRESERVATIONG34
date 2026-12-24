#include "common.hpp"
#include "menu.hpp"
#include "storage.hpp"

// Programmer(s): [YOUR NAMES HERE]
// Purpose: Main program. It only CALLS functions, to show the complete
//          sequence of tasks: load courts/slots -> load reservations ->
//          run the menu -> save data.
//
// Assumptions: see the list at the top of common.hpp.
int main() {
    BookingData data;

    loadConfig(data);
    loadReservations(data);
    runMenuLoop(data);
    saveData(data);

    return 0;
}
