#ifndef DATA_LAYER_H
#define DATA_LAYER_H

#include <string>
#include <vector>
#include "sqlite3.h"

using std::string;
using std::vector;

// Simple structure used to transfer flight information
// from the data layer to the business layer.
struct FlightRecord
{
    int flightID;
    string airline;
    string origin;
    string destination;
    string date;
    string departureTime;
    string arrivalTime;
    double price;
    int totalSeats;
    int availableSeats;
};

struct ReservationRecord
{
    int reservationID;
    int customerID;
    int flightID;

    string airline;
    string origin;
    string destination;
    string flightDate;
    string departureTime;
    string arrivalTime;

    string bookingDate;
    string status;
};

struct BookingConfirmationRecord
{
    // Reservation information
    int reservationID;
    string bookingDate;
    string reservationStatus;

    // Customer information
    int customerID;
    string customerFirstName;
    string customerLastName;
    string customerEmail;

    // Flight information
    int flightID;
    string airline;
    string origin;
    string destination;
    string flightDate;
    string departureTime;
    string arrivalTime;
    double flightPrice;

    // Payment information
    bool hasPayment;
    int paymentID;
    double amountPaid;
    string paymentMethod;
    string cardLast4;
    string paymentDate;
    string paymentStatus;
    string promoCode;
    double discount;
};

struct MonthlyPromotionRecord
{
    string code;
    string description;
    string discountType;
    double discountValue;
    string expiryDate;
};

class Data
{
public:
    Data();  // constructor
    ~Data(); // destructor

    sqlite3 *db; // creation of sqlite3 database

    // FLIGHTS TABLE
    bool addFlight(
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

    bool getFlight(int flightID, FlightRecord &flight);

    void showFlights(); // displays all flights in the database

    // Searches flights in the database.
    // Empty strings mean that filter is ignored.
    vector<FlightRecord> searchFlights(
        const string &origin,
        const string &destination,
        const string &date,
        const string &airline);

    void deleteLastFlight(); // deletes the last flight in the database
    void clearFlights();     // clears the database

    // CUSTOMERS TABLE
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

    void showCustomers();

    bool customerExists(int customerID);

    void deleteCustomer(int customerID);

    void clearCustomers();

    // RESERVATIONS TABLE
    int getAvailableSeats(int flightID);

    int addReservation(
        int customerID,
        int flightID,
        const string &bookingDate);

    vector<ReservationRecord> getReservationsForCustomer(
        int customerID);

    string getReservationStatus(int reservationID);

    bool cancelReservation(int reservationID);

    bool modifyReservation(
        int reservationID, int oldFlightID, int newFlightID);

    int countActiveReservations(int customerID);

    void showReservations();

    void showReservationsForCustomer(int customerID);

    void clearReservations();

    bool getBookingConfirmation(
        int reservationID,
        BookingConfirmationRecord &confirmation);

    // PAYMENTS TABLE
    double getFlightPriceForReservation(int reservationID);

    string getPaymentStatus(int reservationID);

    double getPaymentAmount(int reservationID);

    int addPayment(
        int reservationID,
        double amount,
        const string &method,
        const string &cardLast4,
        const string &paymentDate,
        const string &promoCode = "",
        double discount = 0);

    void showPayments();

    void clearPayments();

    // PROMOTIONS TABLE
    bool addPromotion(
        const string &code,
        const string &description,
        const string &discountType,
        double discountValue,
        const string &expiryDate,
        int maxUses);

    bool getPromotion(
        const string &code,
        string &description,
        string &discountType,
        double &discountValue,
        string &expiryDate,
        int &maxUses,
        int &timesUsed,
        bool &active);

    bool deactivatePromotion(const string &code);

    void showPromotions();

    void clearPromotions();

    bool getMonthlyPromotionForDisplay(
        int customerID,
        const string &today,
        MonthlyPromotionRecord &promotion);
};

#endif
