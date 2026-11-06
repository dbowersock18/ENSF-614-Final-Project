#ifndef DATA_LAYER_H
#define DATA_LAYER_H

#include "sqlite3.h"

class Data {
public:
    Data(); // constructor
    ~Data(); // destructor
    sqlite3* db; // creation of sqlite3 database
    void addFlight(int flightID,
               const string& airline,
               const string& origin,
               const string& destination,
               const string& date,
               double price,
               int totalSeats,
               int availableSeats);    
    void showFlights(); // displays all flights in the database
    void deleteLastFlight(); // deletes the last flight in the database
    void clearFlights(); // clears the database
};

#endif // DATA_LAYER_HXX

// THOUGHTS ON DATA LAYER
// SQL TABLES FOR FLIGHTS, CUSTOMERS, RESERVATIONS, PAYMENTS, PROMTIONS