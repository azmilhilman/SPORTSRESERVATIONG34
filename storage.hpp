#ifndef STORAGE_HPP
#define STORAGE_HPP

#include <string>
#include <vector>

#include "common.hpp"

bool loadList(const std::string& filename, std::vector<std::string>& list);
void loadConfig(BookingData& data);
bool parseReservationLine(const std::string& line, Reservation& r);
void loadReservations(BookingData& data);
bool saveData(const BookingData& data);

#endif
