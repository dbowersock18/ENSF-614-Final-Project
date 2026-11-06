#include <iostream>
using namespace std;

#include <string>
#include "business_logic_layer.h"

void Business::deleteLastEntry(){
    d.deleteLastFlight();
    // TODO add logic here that tells if the database is empty
    cout << "Deleted last flight" << endl;
}

void Business::addFlight(int flightID, const string& airline, const string& origin, const string& destination, const string& date, double price, int totalSeats)
    {
    int availableSeats = totalSeats;
    d.addFlight(
        flightID,
        airline,
        origin,
        destination,
        date,
        price,
        totalSeats,
        availableSeats
    );
    }

void Business::addFlight(Flight& flight){
    int flightID = flight.getFlightID();
    string airline = flight.getAirline();
    string origin = flight.getOrigin();
    string destination = flight.getDestination();
    string date = flight.getDate();
    double price = flight.getPrice();
    int totalSeats = flight.getTotalSeats();
    int availableSeats = flight.getAvailableSeats();
    d.addFlight(
        flightID,
        airline,
        origin,
        destination,
        date,
        price,
        totalSeats,
        availableSeats
    );
}

void Business::showFlights(){
    d.showFlights();
}

// Class Flight specific behaviour
// Constructor
Flight::Flight(int flightID,
               const string& airline,
               const string& origin,
               const string& destination,
               const string& date,
               double price,
               int totalSeats)
               :flightID(flightID), 
                airline(airline),
                origin(origin),
                destination(destination), 
                date(date),
                price(price),
                totalSeats(totalSeats)
               {
                    availableSeats = totalSeats;
               }

// setters and getters
int Flight::getFlightID() const {
    return flightID;
}

std::string Flight::getAirline() const {
    return airline;
}

std::string Flight::getOrigin() const {
    return origin;
}

std::string Flight::getDestination() const {
    return destination;
}

std::string Flight::getDate() const {
    return date;
}

double Flight::getPrice() const {
    return price;
}

int Flight::getTotalSeats() const {
    return totalSeats;
}

int Flight::getAvailableSeats() const {
    return availableSeats;
}
