#ifndef COMMON_HPP
#define COMMON_HPP

#include <string>
#include <vector>

// ======================================================================
// ASSUMPTIONS (also written in the report)
//  1. One venue. One booking = one court + one time slot + one date.
//  2. Courts and time slots are NOT fixed in the code. They are read from
//     courts.txt and slots.txt (one per line), so the program works with
//     any number of courts and slots. Names/labels must be unique.
//  3. If courts.txt or slots.txt is missing/empty, default ones are used.
//  4. Dates are typed as DD/MM/YYYY, years MIN_YEAR to MAX_YEAR.
//     Past dates are allowed (so any test data can be used).
//  5. No payment and no user accounts. Anyone can cancel any reservation.
//  6. A customer name is 1 to MAX_NAME_LENGTH characters, may contain
//     spaces, and may not contain the '|' character (used in the file).
//  7. reservations.txt is written by this program. Lines with missing
//     fields, an unknown court/slot, or a double booking are skipped
//     with a warning when the file is loaded.
//  8. Reservations are listed in the order they were booked.
//  9. Data is saved automatically after every booking or cancellation.
// ======================================================================

// ---------- File names ----------
const std::string COURTS_FILE = "courts.txt";
const std::string SLOTS_FILE = "slots.txt";
const std::string RESERVATIONS_FILE = "reservations.txt";

// ---------- Limits ----------
const int MAX_NAME_LENGTH = 30;
const int MIN_YEAR = 2026;
const int MAX_YEAR = 2036;
const char FIELD_DELIMITER = '|';

// ---------- Data types shared by all files ----------

// One booking made by one customer
struct Reservation {
    std::string name;
    std::string court;   // the court's NAME, e.g. "Futsal Court"
    std::string slot;    // the slot's LABEL, e.g. "08:00 - 10:00"
    std::string date;    // always DD/MM/YYYY with leading zeros
};

// Everything the program needs, bundled so we can pass ONE thing around
struct BookingData {
    std::vector<std::string> courts;        // loaded from courts.txt
    std::vector<std::string> slots;         // loaded from slots.txt
    std::vector<Reservation> reservations;  // loaded from reservations.txt
};

#endif
