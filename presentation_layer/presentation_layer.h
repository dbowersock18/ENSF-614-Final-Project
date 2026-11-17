#include "../business_logic_layer/business_logic_layer.h"

class Presentation
{
public:
    Business b;
    void testButtonClickAddFlight(
        int flightID,
        const string& airline,
        const string& origin,
        const string& destination,
        const string& date,
        double price,
        int totalSeats); // adds flight to database
    void testButtonClickShowFlights(); // shows all flights in SQL
    void testButtonDeleteLastFlight(); // deletes the last flight in sql

    void testButtonClickAddCustomer(
        int customerID,
        const string& firstName,
        const string& lastName,
        const string& email,
        const string& phone); // adds customer to database
    void testButtonClickShowCustomers(); // shows all customers in SQL
    void testButtonDeleteCustomer(int customerID); // deletes a customer by ID

    void testButtonClickBookFlight(int customerID, int flightID); // books a seat on a flight for a customer
    void testButtonClickCancelReservation(int reservationID); // cancels a reservation
    void testButtonClickShowReservations(); // shows all reservations in SQL
    void testButtonClickShowCustomerReservations(int customerID); // shows one customer's reservations

    void testButtonClickPayReservation(int reservationID, const string& method, const string& cardNumber); // pays for a reservation
    void testButtonClickShowPayments(); // shows all payments in SQL
};