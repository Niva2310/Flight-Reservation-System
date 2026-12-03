# Flight Reservation System (C++)

A console-based flight reservation program written in C++ using object-oriented design.

## Features
- View all available flights and search by destination
- Book and cancel a flight (available seat count updates)
- Register, log in, log out and change password
- View your bookings, and view all bookings
- Update flight details (flight number, destination, seats)

## How it is built
- Classes: `Flight`, `User`, `ReservationSystem`
- C++ standard library only: `vector`, `map`, `string`, `algorithm`
- Menu-driven console interface with 12 options

## Notes
- Data is held in memory only and resets when the program exits. It starts with 4 sample flights.
- Learning project: passwords are stored as plain text and there is no database or file storage.
- `interface.html` and `design.css` are a basic front-end mock-up of a flight search form. They are not connected to the C++ program.

## Build and run
```
g++ flightrese.cpp -o flight_reservation
./flight_reservation
```
