#ifndef BOOKING_HPP
#define BOOKING_HPP

#include <string>
#include <vector>

#include "common.hpp"

bool isSlotAvailable(const std::vector<Reservation>& reservations,
                     const std::string& court, const std::string& slot,
                     const std::string& date);
std::string selectCourt(const BookingData& data);
std::string selectTimeSlot(const BookingData& data, const std::string& court, const std::string& date);
void makeReservation(BookingData& data);

#endif
