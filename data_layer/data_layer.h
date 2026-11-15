#ifndef DATA_LAYER_H
#define DATA_LAYER_H

#include <string>
#include "sqlite3.h"
using std::string;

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

    // CUSTOMERS TABLE
    bool addCustomer(int customerID,
                     const string& firstName,
                     const string& lastName,
                     const string& email,
                     const string& phone); // returns false if insert failed (e.g. duplicate ID or email)
    void showCustomers(); // displays all customers in the database
    bool customerExists(int customerID); // true if a customer with this ID is in the database
    void deleteCustomer(int customerID); // deletes one customer by ID
    void clearCustomers(); // clears the customers table
};

#endif // DATA_LAYER_HXX

// THOUGHTS ON DATA LAYER
// SQL TABLES FOR FLIGHTS, CUSTOMERS, RESERVATIONS, PAYMENTS, PROMTIONS