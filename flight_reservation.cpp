#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Flight {
public:
    string flightNumber;
    string destination;
    int availableSeats;

    Flight(string flightNum, string dest, int seats)
        : flightNumber(flightNum), destination(dest), availableSeats(seats) {}

    void displayDetails() {
        cout << "Flight Number: " << flightNumber << "\nDestination: " << destination
             << "\nAvailable Seats: " << availableSeats << endl;
    }
};

class ReservationSystem {
    vector<Flight> flights;

public:
    ReservationSystem() {
        // Adding some flights for demonstration
        flights.push_back(Flight("AI101", "New York", 100));
        flights.push_back(Flight("BA202", "London", 50));
        flights.push_back(Flight("QF303", "Sydney", 30));
    }

    void displayFlights() {
        cout << "\nAvailable Flights:\n";
        for (auto& flight : flights) {
            flight.displayDetails();
            cout << "----------------------------\n";
        }
    }

    void bookFlight() {
        string flightNumber;
        cout << "Enter Flight Number to book: ";
        cin >> flightNumber;

        for (auto& flight : flights) {
            if (flight.flightNumber == flightNumber) {
                if (flight.availableSeats > 0) {
                    flight.availableSeats--;
                    cout << "Flight booked successfully!\n";
                } else {
                    cout << "Sorry, no seats available.\n";
                }
                return;
            }
        }
        cout << "Flight not found.\n";
    }

    void cancelBooking() {
        string flightNumber;
        cout << "Enter Flight Number to cancel booking: ";
        cin >> flightNumber;

        for (auto& flight : flights) {
            if (flight.flightNumber == flightNumber) {
                flight.availableSeats++;
                cout << "Booking canceled successfully!\n";
                return;
            }
        }
        cout << "Flight not found.\n";
    }
};

int main() {
    ReservationSystem system;
    int choice;

    do {
        cout << "\nFlight Reservation System\n";
        cout << "1. View Flights\n";
        cout << "2. Book a Flight\n";
        cout << "3. Cancel Booking\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                system.displayFlights();
                break;
            case 2:
                system.bookFlight();
                break;
            case 3:
                system.cancelBooking();
                break;
            case 4:
                cout << "Exiting system...\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 4);

    return 0;
}
