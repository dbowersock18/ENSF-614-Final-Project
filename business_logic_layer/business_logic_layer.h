#ifndef BUSINESS
#define BUSINESS

#include <string>
#include <vector>
#include "../data_layer/data_layer.h"

using namespace std;

class Flight;      // forward declaration
class Customer;    // forward declaration
class Reservation; // forward declaration
class Payment;     // forward declaration
class Promotion;   // forward declaration

class Business
{
public:
    Data d;

    // Flight behaviour
    void deleteLastEntry(); // deletes the last entry in the database

    bool addFlight(
        int flightID,
        const string &airline,
        const string &origin,
        const string &destination,
        const string &date,
        double price,
        int totalSeats,
        const string &departureTime,
        const string &arrivalTime);

    bool updateFlight(
        int flightID,
        const string &airline,
        const string &origin,
        const string &destination,
        const string &date,
        double price,
        int totalSeats,
        const string &departureTime,
        const string &arrivalTime);

    bool deleteFlight(int flightID);

    bool addFlight(Flight &flight);

    void showFlights();

    // Searches flights in the database.
    // Empty strings mean that filter is ignored.
    vector<Flight> searchFlights(
        const string &origin,
        const string &destination,
        const string &date,
        const string &airline);

    // Customer behaviour
    bool getCustomer(
        int customerID, string &firstName, string &lastName,
        string &email, string &phone);

    bool addCustomer(
        int customerID,
        const string &firstName,
        const string &lastName,
        const string &email,
        const string &phone);

    bool updateCustomer(
        int customerID,
        const string &firstName,
        const string &lastName,
        const string &email,
        const string &phone);

    bool addCustomer(Customer &customer);

    void showCustomers();

    void deleteCustomer(int customerID);

    // Reservation behaviour
    int bookFlight(
        int customerID,
        int flightID);

    bool cancelReservation(int reservationID);

    bool customerExists(int customerID);

    bool modifyReservation(
        int customerID, int reservationID, int newFlightID, string &error);

    void showReservations();

    void showCustomerReservations(int customerID);

    vector<ReservationRecord> getCustomerReservations(
        int customerID);

    bool getBookingConfirmation(
        int reservationID,
        BookingConfirmationRecord &confirmation);

    // Payment behaviour
    int payForReservation(
        int reservationID,
        const string &method,
        const string &cardNumber,
        const string &promoCode = "");

    void showPayments();

    // Promotion behaviour
    bool addPromotion(
        const string &code,
        const string &description,
        const string &discountType,
        double discountValue,
        const string &expiryDate,
        int maxUses);

    bool deactivatePromotion(const string &code);

    void showPromotions();
    bool getMonthlyPromotionForDisplay(
        int customerID,
        MonthlyPromotionRecord &promotion);
};

// ---------------- FLIGHT ----------------

class Flight
{
private:
    int flightID;
    string airline;
    string destination;
    string origin;
    string date;
    string departureTime;
    string arrivalTime;
    double price;
    int totalSeats;
    int availableSeats;

public:
    // Constructor used when creating a new flight.
    // Available seats automatically starts at totalSeats.
    Flight(
        int flightID,
        const string &airline,
        const string &origin,
        const string &destination,
        const string &date,
        double price,
        int totalSeats,
        const string &departureTime,
        const string &arrivalTime);

    // Constructor used when loading an existing flight
    // from the database.
    Flight(
        int flightID,
        const string &airline,
        const string &origin,
        const string &destination,
        const string &date,
        double price,
        int totalSeats,
        int availableSeats,
        const string &departureTime,
        const string &arrivalTime);

    // Getters
    int getFlightID() const;

    string getAirline() const;

    string getOrigin() const;

    string getDestination() const;

    string getDate() const;

    string getDepartureTime() const;

    string getArrivalTime() const;

    double getPrice() const;

    int getTotalSeats() const;

    int getAvailableSeats() const;
};

// ---------------- CUSTOMER ----------------

class Customer
{
private:
    int customerID;
    string firstName;
    string lastName;
    string email;
    string phone;

public:
    // Constructor
    Customer(
        int customerID,
        const string &firstName,
        const string &lastName,
        const string &email,
        const string &phone);

    // Getters
    int getCustomerID() const;

    string getFirstName() const;

    string getLastName() const;

    string getFullName() const;

    string getEmail() const;

    string getPhone() const;

    // Setters (ID is fixed once created)
    void setEmail(const string &email);

    void setPhone(const string &phone);
};

// ---------------- RESERVATION ----------------

class Reservation
{
private:
    int reservationID;
    int customerID;
    int flightID;
    string bookingDate;
    string status; // "CONFIRMED" or "CANCELLED"

public:
    // Constructor
    Reservation(
        int reservationID,
        int customerID,
        int flightID,
        const string &bookingDate,
        const string &status = "CONFIRMED");

    // Getters
    int getReservationID() const;

    int getCustomerID() const;

    int getFlightID() const;

    string getBookingDate() const;

    string getStatus() const;

    bool isConfirmed() const;

    // Setter
    void cancel();
};

// ---------------- PAYMENT ----------------

class Payment
{
private:
    int paymentID;
    int reservationID;
    double amount;

    string method; // "CREDIT" or "DEBIT"

    string cardLast4; // only the last 4 digits are kept

    string paymentDate;

    string status; // "PAID" or "REFUNDED"

public:
    // Constructor
    Payment(
        int paymentID,
        int reservationID,
        double amount,
        const string &method,
        const string &cardLast4,
        const string &paymentDate,
        const string &status = "PAID");

    // Getters
    int getPaymentID() const;

    int getReservationID() const;

    double getAmount() const;

    string getMethod() const;

    string getCardLast4() const;

    string getPaymentDate() const;

    string getStatus() const;

    bool isPaid() const;

    // Setter
    void refund();
};

// ---------------- PROMOTION ----------------

class Promotion
{
private:
    string code;

    string description;

    string discountType; // "PERCENT" or "FIXED"

    double discountValue;

    string expiryDate; // YYYY/MM/DD

    int maxUses;

    int timesUsed;

    bool active;

public:
    // Constructor
    Promotion(
        const string &code,
        const string &description,
        const string &discountType,
        double discountValue,
        const string &expiryDate,
        int maxUses,
        int timesUsed = 0,
        bool active = true);

    // Getters
    string getCode() const;

    string getDescription() const;

    string getDiscountType() const;

    double getDiscountValue() const;

    string getExpiryDate() const;

    int getMaxUses() const;

    int getTimesUsed() const;

    bool isActive() const;

    // Promotion rules
    bool isExpired(const string &today) const;

    bool hasUsesLeft() const;

    double discountFor(double price) const;

    // Setter
    void deactivate();
};

// Thoughts on Business Class
// Classes: Flight, Customer, Reservation, Payment, Promotion
// Controllers: Booking, Flight, Customer, Promotion

#endif // BUSINESS
