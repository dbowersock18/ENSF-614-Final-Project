#ifndef DATA_LAYER_H
#define DATA_LAYER_H

#include "sqlite3.h"

class Data {
public:
    Data(); // constructor
    ~Data(); // destructor
    sqlite3* db; // creation of sqlite3 database
    void addFlight(const string& name, int price); // inserts flight into database
    void showFlights(); // displays all flights in the database
    void deleteLastFlight(); // deletes the last flight in the database
    void clearFlights(); // clears the database
};

#endif // DATA_LAYER_HXX

// THOUGHTS ON DATA LAYER
// SQL TABLES FOR FLIGHTS, CUSTOMERS, RESERVATIONS, PAYMENTS, PROMTIONS