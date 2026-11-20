#ifndef BUSINESS
#define BUSINESS

#include <string>
#include "../data_layer//data_layer.h"

class Flight; // forward declaration
class Customer; // forward declaration
class Reservation; // forward declaration
class Payment; // forward declaration
class Promotion; // forward declaration

class Business{
public:
    Data d;
    void deleteLastEntry(); // deletes the last entry in the database
    void addFlight(int flightID, const string& airline, const string& origin, const string& destination, const string& date, double price, int totalSeats); // adds flight to the database if imformation is passed along
    void addFlight(Flight& flight); // add flight to database if flight object is passed
    void showFlights(); // shows all flights in the database

    // Customer behaviour
    bool addCustomer(int customerID, const string& firstName, const string& lastName, const string& email, const string& phone); // validates then adds customer, returns false if rejected
    bool addCustomer(Customer& customer); // add customer to database if customer object is passed
    void showCustomers(); // shows all customers in the database
    void deleteCustomer(int customerID); // deletes a customer if they exist and have no active reservations

    // Reservation behaviour
    int bookFlight(int customerID, int flightID); // books a seat if customer and flight exist and a seat is free, returns reservationID or -1
    bool cancelReservation(int reservationID); // cancels a confirmed reservation, frees the seat and refunds any payment
    void showReservations(); // shows all reservations
    void showCustomerReservations(int customerID); // shows one customer's reservations

    // Payment behaviour
    int payForReservation(int reservationID, const string& method, const string& cardNumber, const string& promoCode = ""); // charges the flight price (minus any promo discount), returns paymentID or -1
    void showPayments(); // shows all payments

    // Promotion behaviour
    bool addPromotion(const string& code, const string& description, const string& discountType,
                      double discountValue, const string& expiryDate, int maxUses); // validates then adds a promo code, returns false if rejected
    bool deactivatePromotion(const string& code); // stops a promo code from being used
    void showPromotions(); // shows all promotions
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

class Customer {
private:
    int customerID;
    string firstName;
    string lastName;
    string email;
    string phone;
public:
    // Constructor
    Customer (int customerID, const string& firstName, const string& lastName, const string& email, const string& phone);
    // getters
    int getCustomerID() const;
    string getFirstName() const;
    string getLastName() const;
    string getFullName() const;
    string getEmail() const;
    string getPhone() const;
    // setters (ID is fixed once created)
    void setEmail(const string& email);
    void setPhone(const string& phone);
};

class Reservation {
private:
    int reservationID;
    int customerID;
    int flightID;
    string bookingDate;
    string status; // "CONFIRMED" or "CANCELLED"
public:
    // Constructor
    Reservation (int reservationID, int customerID, int flightID, const string& bookingDate, const string& status = "CONFIRMED");
    // getters
    int getReservationID() const;
    int getCustomerID() const;
    int getFlightID() const;
    string getBookingDate() const;
    string getStatus() const;
    bool isConfirmed() const;
    // setters
    void cancel(); // sets status to CANCELLED
};

class Payment {
private:
    int paymentID;
    int reservationID;
    double amount;
    string method; // "CREDIT" or "DEBIT"
    string cardLast4; // only the last 4 digits are ever kept
    string paymentDate;
    string status; // "PAID" or "REFUNDED"
public:
    // Constructor
    Payment (int paymentID, int reservationID, double amount, const string& method, const string& cardLast4, const string& paymentDate, const string& status = "PAID");
    // getters
    int getPaymentID() const;
    int getReservationID() const;
    double getAmount() const;
    string getMethod() const;
    string getCardLast4() const;
    string getPaymentDate() const;
    string getStatus() const;
    bool isPaid() const;
    // setters
    void refund(); // sets status to REFUNDED
};

class Promotion {
private:
    string code;
    string description;
    string discountType; // "PERCENT" or "FIXED"
    double discountValue; // 10 = 10% off (PERCENT) or $10 off (FIXED)
    string expiryDate; // YYYY/MM/DD, last day the code works
    int maxUses;
    int timesUsed;
    bool active;
public:
    // Constructor
    Promotion (const string& code, const string& description, const string& discountType, double discountValue,
               const string& expiryDate, int maxUses, int timesUsed = 0, bool active = true);
    // getters
    string getCode() const;
    string getDescription() const;
    string getDiscountType() const;
    double getDiscountValue() const;
    string getExpiryDate() const;
    int getMaxUses() const;
    int getTimesUsed() const;
    bool isActive() const;
    // promotion rules
    bool isExpired(const string& today) const; // true if today is after the expiry date
    bool hasUsesLeft() const; // true if timesUsed < maxUses
    double discountFor(double price) const; // dollars off this price (never more than the price)
    // setters
    void deactivate(); // sets active to false
};

// Thoughts on Business Class
// Classes: Flight, Customer, Reservatoin, Payment, Promotion
// Controllers: Booking, Flight, Customer, Promotion

#endif //BUSINESS