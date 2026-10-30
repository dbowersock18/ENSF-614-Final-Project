#ifndef DATA_LAYER_H
#define DATA_LAYER_H

#include "sqlite3.h"

class Data {
public:
    Data(); // constructor
    ~Data(); // destructor
    void printTestData(); // Simulates printing of test data
    sqlite3* db; // creation of sqlite3 database
    void addFlight(const string& name, int price); // inserts flight into database
    void showFlights(); // displays all flights in the database
};

#endif // DATA_LAYER_HXX