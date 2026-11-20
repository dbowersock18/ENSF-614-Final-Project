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

    // RESERVATIONS TABLE
    int getAvailableSeats(int flightID); // seats left on a flight, -1 if the flight does not exist
    int addReservation(int customerID, int flightID, const string& bookingDate); // inserts reservation AND takes a seat in one transaction, returns new reservationID or -1
    string getReservationStatus(int reservationID); // "CONFIRMED", "CANCELLED", or "" if not found
    bool cancelReservation(int reservationID); // marks CANCELLED, gives the seat back AND refunds any payment in one transaction
    int countActiveReservations(int customerID); // number of CONFIRMED reservations a customer has
    void showReservations(); // displays all reservations with customer name and route
    void showReservationsForCustomer(int customerID); // displays one customer's reservations
    void clearReservations(); // clears the reservations table

    // PAYMENTS TABLE
    double getFlightPriceForReservation(int reservationID); // price of the flight a reservation is for, -1 if not found
    string getPaymentStatus(int reservationID); // "PAID", "REFUNDED", or "" if the reservation has no payment
    double getPaymentAmount(int reservationID); // amount paid for a reservation, 0 if none
    int addPayment(int reservationID, double amount, const string& method, const string& cardLast4, const string& paymentDate,
                   const string& promoCode = "", double discount = 0); // counts the promo use AND inserts the payment in one transaction, returns new paymentID or -1
    void showPayments(); // displays all payments
    void clearPayments(); // clears the payments table

    // PROMOTIONS TABLE
    bool addPromotion(const string& code, const string& description, const string& discountType,
                      double discountValue, const string& expiryDate, int maxUses); // returns false if insert failed
    bool getPromotion(const string& code, string& description, string& discountType, double& discountValue,
                      string& expiryDate, int& maxUses, int& timesUsed, bool& active); // fills the out-params, returns false if code not found
    bool deactivatePromotion(const string& code); // sets active = 0, returns false if code not found
    void showPromotions(); // displays all promotions
    void clearPromotions(); // clears the promotions table
};

#endif // DATA_LAYER_HXX

// THOUGHTS ON DATA LAYER
// SQL TABLES FOR FLIGHTS, CUSTOMERS, RESERVATIONS, PAYMENTS, PROMTIONS