#include "input.hpp"

#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>

#include "common.hpp"

// Programmer(s): [YOUR NAMES HERE]
// Purpose: Prints the prompt and reads one whole line from the keyboard.
//          If the input stream is closed (Ctrl+D / Ctrl+Z) it ends the
//          program, so no input loop can ever run forever.
std::string readLine(const std::string& prompt) {
    std::string line;
    std::cout << prompt;
    if (!std::getline(std::cin, line)) {
        std::cout << "\nInput closed. Exiting program.\n";
        std::exit(0);
    }
    return line;
}

// Programmer(s): [YOUR NAMES HERE]
// Purpose: Keeps asking until the user types a whole number between
//          minValue and maxValue. Rejects letters, symbols, "5abc", blanks.
int getValidInt(const std::string& prompt, int minValue, int maxValue) {
    while (true) {
        std::string line = readLine(prompt);
        std::istringstream iss(line);
        int value;
        char extra;

        // Must read a number and nothing may be left over after it
        if ((iss >> value) && !(iss >> extra)) {
            if (value >= minValue && value <= maxValue) {
                return value;
            }
        }
        std::cout << "Invalid input. Please enter a number from "
                  << minValue << " to " << maxValue << ".\n";
    }
}

// Programmer(s): [YOUR NAMES HERE]
// Purpose: Keeps asking until the user types a usable customer name
//          (not empty, not too long, no '|' character).
std::string getValidName(const std::string& prompt) {
    while (true) {
        std::string name = readLine(prompt);

        if (name.find_first_not_of(" \t") == std::string::npos) {
            std::cout << "Name cannot be empty.\n";
        } else if (name.length() > static_cast<size_t>(MAX_NAME_LENGTH)) {
            std::cout << "Name is too long (maximum " << MAX_NAME_LENGTH << " characters).\n";
        } else if (name.find(FIELD_DELIMITER) != std::string::npos) {
            std::cout << "Name cannot contain the '" << FIELD_DELIMITER << "' character.\n";
        } else {
            return name;
        }
    }
}

// Programmer(s): [YOUR NAMES HERE]
// Purpose: Keeps asking until the user types a real calendar date as
//          DD/MM/YYYY (checks month lengths and leap years). Returns it
//          in a clean DD/MM/YYYY form, e.g. "5/3/2027" -> "05/03/2027".
std::string getValidDate(const std::string& prompt) {
    const int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    while (true) {
        std::string line = readLine(prompt);
        std::istringstream iss(line);
        int day, month, year;
        char slash1, slash2, extra;

        // Must look like number / number / number with nothing left over
        if ((iss >> day >> slash1 >> month >> slash2 >> year) &&
            !(iss >> extra) && slash1 == '/' && slash2 == '/' &&
            year >= MIN_YEAR && year <= MAX_YEAR && month >= 1 && month <= 12) {

            // Leap year: divisible by 4, except centuries, unless divisible by 400
            bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
            int maxDay = days[month - 1];
            if (month == 2 && isLeap) {
                maxDay = 29;
            }

            if (day >= 1 && day <= maxDay) {
                std::ostringstream out;
                out << std::setfill('0')
                    << std::setw(2) << day << "/"
                    << std::setw(2) << month << "/"
                    << std::setw(4) << year;
                return out.str();
            }
        }
        std::cout << "Invalid date. Use DD/MM/YYYY with a real date between "
                  << MIN_YEAR << " and " << MAX_YEAR << " (e.g. 05/12/2026).\n";
    }
}
