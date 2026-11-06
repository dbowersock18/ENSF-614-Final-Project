#ifndef BUSINESS
#define BUSINESS

#include <string>
#include "../data_layer//data_layer.h"

class Flight; // forward declaration

class Business{
public:
    Data d;
    void deleteLastEntry(); // deletes the last entry in the database
    void addFlight(int flightID, const string& airline, const string& origin, const string& destination, const string& date, double price, int totalSeats); // adds flight to the database if imformation is passed along
    void addFlight(Flight& flight); // add flight to database if flight object is passed
    void showFlights(); // shows all flights in the database
};

class Flight {
private:
    int flightID; 
    string airline;
    string destination;
    string origin;
    string date;
    double price;
    int totalSeats;
    int availableSeats; 
public:
    // Constructor
    Flight (int flightID, const string& airline, const string& origin, const string& destination, const string& date, double price, int totalSeats);
    // getters and setters
    int getFlightID() const;
    string getAirline() const;
    string getOrigin() const;
    string getDestination() const;
    string getDate() const;
    double getPrice() const;
    int getTotalSeats() const;
    int getAvailableSeats() const; 
};

// Thoughts on Business Class
// Classes: Flight, Customer, Reservatoin, Payment, Promotion
// Controllers: Booking, Flight, Customer, Promotion

#endif //BUSINESS