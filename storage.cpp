#include "storage.hpp"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>

#include "booking.hpp"

// Programmer(s): [YOUR NAMES HERE]
// Purpose: Reads a text file (one item per line, blank lines ignored) into
//          a list. Returns false if the file cannot be opened.
bool loadList(const std::string& filename, std::vector<std::string>& list) {
    std::ifstream file(filename.c_str());
    if (!file) {
        return false;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1);  // remove Windows line ending
        }
        if (line.find_first_not_of(" \t") != std::string::npos) {
            list.push_back(line);
        }
    }
    return true;
}

// Programmer(s): [YOUR NAMES HERE]
// Purpose: Loads the courts and time slots from their files. Uses default
//          ones if a file is missing or empty.
void loadConfig(BookingData& data) {
    const std::string defaultCourts[] = {"Basketball Court", "Futsal Court", "Badminton Court"};
    const std::string defaultSlots[] = {"08:00 - 10:00", "10:00 - 12:00", "12:00 - 14:00",
                                        "14:00 - 16:00", "16:00 - 18:00", "18:00 - 20:00"};

    data.courts.clear();
    data.slots.clear();

    loadList(COURTS_FILE, data.courts);
    loadList(SLOTS_FILE, data.slots);

    if (data.courts.empty()) {
        std::cout << "No courts file found. Using default courts.\n";
        for (size_t i = 0; i < sizeof(defaultCourts) / sizeof(defaultCourts[0]); i++) {
            data.courts.push_back(defaultCourts[i]);
        }
    }
    if (data.slots.empty()) {
        std::cout << "No slots file found. Using default time slots.\n";
        for (size_t i = 0; i < sizeof(defaultSlots) / sizeof(defaultSlots[0]); i++) {
            data.slots.push_back(defaultSlots[i]);
        }
    }

    std::cout << "Loaded " << data.courts.size() << " court(s) and "
              << data.slots.size() << " time slot(s).\n";
}

// Programmer(s): [YOUR NAMES HERE]
// Purpose: Splits one file line "name|court|slot|date" into a Reservation.
//          Returns false if the line does not have exactly 4 fields.
bool parseReservationLine(const std::string& line, Reservation& r) {
    std::istringstream iss(line);
    std::string extra;

    return std::getline(iss, r.name, FIELD_DELIMITER) &&
           std::getline(iss, r.court, FIELD_DELIMITER) &&
           std::getline(iss, r.slot, FIELD_DELIMITER) &&
           std::getline(iss, r.date, FIELD_DELIMITER) &&
           !std::getline(iss, extra, FIELD_DELIMITER);
}

// Programmer(s): [YOUR NAMES HERE]
// Purpose: Reads reservations.txt into the list. Skips bad lines (wrong
//          format, unknown court/slot, or a double booking) with a warning.
void loadReservations(BookingData& data) {
    data.reservations.clear();

    std::ifstream file(RESERVATIONS_FILE.c_str());
    if (!file) {
        std::cout << "No reservation file found. Starting with an empty list.\n";
        return;
    }

    std::string line;
    int lineNumber = 0;
    int skipped = 0;

    while (std::getline(file, line)) {
        lineNumber++;
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1);
        }
        if (line.find_first_not_of(" \t") == std::string::npos) {
            continue;  // blank line
        }

        Reservation r;
        bool ok = parseReservationLine(line, r);

        // The court and slot must exist, and the slot must not be taken already
        if (ok) {
            ok = !r.name.empty() &&
                 std::find(data.courts.begin(), data.courts.end(), r.court) != data.courts.end() &&
                 std::find(data.slots.begin(), data.slots.end(), r.slot) != data.slots.end() &&
                 isSlotAvailable(data.reservations, r.court, r.slot, r.date);
        }

        if (ok) {
            data.reservations.push_back(r);
        } else {
            skipped++;
            std::cout << "Warning: skipped invalid record on line " << lineNumber << ".\n";
        }
    }

    std::cout << "Loaded " << data.reservations.size() << " reservation(s)";
    if (skipped > 0) {
        std::cout << " (" << skipped << " skipped)";
    }
    std::cout << ".\n";
}

// Programmer(s): [YOUR NAMES HERE]
// Purpose: Writes all reservations to reservations.txt, one per line as
//          name|court|slot|date. Returns false if the file cannot be written.
bool saveData(const BookingData& data) {
    std::ofstream file(RESERVATIONS_FILE.c_str());
    if (!file) {
        std::cout << "Error: could not write to " << RESERVATIONS_FILE << ".\n";
        return false;
    }

    for (size_t i = 0; i < data.reservations.size(); i++) {
        const Reservation& r = data.reservations[i];
        file << r.name << FIELD_DELIMITER << r.court << FIELD_DELIMITER
             << r.slot << FIELD_DELIMITER << r.date << "\n";
    }

    std::cout << "(Data saved: " << data.reservations.size() << " reservation(s).)\n";
    return true;
}
