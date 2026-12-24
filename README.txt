SPORTS RESERVATION SYSTEM (17 functions)

Build (all .cpp files together):
  g++ -std=c++11 main.cpp input.cpp booking.cpp manage.cpp menu.cpp storage.cpp -o sports

Run from THIS folder so the program finds the data files:
  ./sports        (Windows: sports.exe)

Data files (plain text, also the report appendix):
  courts.txt        one court name per line
  slots.txt         one time-slot label per line
  reservations.txt  one booking per line:  name|court|slot|date

Before submitting: find-and-replace  [YOUR NAMES HERE]  with the programmers' names.
(If different people wrote different functions, put each person's name on their own functions.)

SUGGESTED SPLIT FOR 4 PEOPLE
  Person A: input.cpp + main.cpp
            readLine, getValidInt, getValidName, getValidDate               (4)
  Person B: booking.cpp
            isSlotAvailable, selectCourt, selectTimeSlot, makeReservation   (4)
  Person C: manage.cpp + menu.cpp
            viewReservations, cancelReservation, displayMenu, runMenuLoop   (4)
  Person D: storage.cpp
            loadList, loadConfig, parseReservationLine, loadReservations, saveData (5)
  Everyone agrees on common.hpp first. Person A should finish first because
  getValidInt is used by B and C.
