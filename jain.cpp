#include <iostream>
#include <string>
#include <vector>
#include <map>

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

class User {
public:
    string username;
    string password;
    vector<string> bookedFlights;

    User(string user, string pass) : username(user), password(pass) {}
};

class ReservationSystem {
    vector<Flight> flights;
    map<string, User> users;  // Store registered users
    string loggedInUser;

public:
    ReservationSystem() {
        // Adding some flights for demonstration
        flights.push_back(Flight("AI101", "New York", 100));
        flights.push_back(Flight("BA202", "London", 50));
        flights.push_back(Flight("QF303", "Sydney", 30));
        flights.push_back(Flight("AI404", "New York", 20)); // Adding more flights
    }

    void displayFlights() {
        cout << "\nAvailable Flights:\n";
        for (auto& flight : flights) {
            flight.displayDetails();
            cout << "----------------------------\n";
        }
    }

    void searchFlightsByDestination() {
        string destination;
        cout << "Enter destination to search for flights: ";
        cin >> destination;

        bool found = false;
        cout << "\nFlights to " << destination << ":\n";
        for (auto& flight : flights) {
            if (flight.destination == destination) {
                flight.displayDetails();
                found = true;
            }
        }

        if (!found) {
            cout << "No flights found to " << destination << ".\n";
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
                    if (!loggedInUser.empty()) {
                        users[loggedInUser].bookedFlights.push_back(flightNumber);
                    }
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
                if (!loggedInUser.empty()) {
                    auto& bookings = users[loggedInUser].bookedFlights;
                    bookings.erase(remove(bookings.begin(), bookings.end(), flightNumber), bookings.end());
                }
                return;
            }
        }
        cout << "Flight not found.\n";
    }

    void viewBookingDetails() {
        if (loggedInUser.empty()) {
            cout << "Please log in to view your bookings.\n";
            return;
        }

        cout << "\nBooking Details for " << loggedInUser << ":\n";
        if (users[loggedInUser].bookedFlights.empty()) {
            cout << "No bookings found.\n";
        } else {
            for (const auto& flight : users[loggedInUser].bookedFlights) {
                cout << flight << endl;
            }
        }
    }

    void registerUser() {
        string username, password;
        cout << "Enter a username: ";
        cin >> username;
        cout << "Enter a password: ";
        cin >> password;

        users[username] = User(username, password);
        cout << "Registration successful!\n";
    }

    void loginUser() {
        string username, password;
        cout << "Enter your username: ";
        cin >> username;
        cout << "Enter your password: ";
        cin >> password;

        if (users.find(username) != users.end() && users[username].password == password) {
            loggedInUser = username;
            cout << "Login successful!\n";
        } else {
            cout << "Invalid username or password.\n";
        }
    }
};

int main() {
    ReservationSystem system;
    int choice;

    do {
        cout << "\nFlight Reservation System\n";
        cout << "1. View Flights\n";
        cout << "2. Search Flights by Destination\n";
        cout << "3. Book a Flight\n";
        cout << "4. Cancel Booking\n";
        cout << "5. View Booking Details\n";
        cout << "6. Register User\n";
        cout << "7. Login\n";
        cout << "8. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                system.displayFlights();
                break;
            case 2:
                system.searchFlightsByDestination();
                break;
            case 3:
                system.bookFlight();
                break;
            case 4:
                system.cancelBooking();
                break;
            case 5:
                system.viewBookingDetails();
                break;
            case 6:
                system.registerUser();
                break;
            case 7:
                system.loginUser();
                break;
            case 8:
                cout << "Exiting system...\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 8);

    return 0;
}

