#include <iostream>
using namespace std;

#include <string>
#include <ctime>
#include <cctype>
#include <iomanip>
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

// ---------------- CUSTOMER ----------------

// Business rules for a customer before it reaches the database
bool Business::addCustomer(int customerID, const string& firstName, const string& lastName, const string& email, const string& phone)
{
    if (customerID <= 0)
    {
        cout << "Customer not added: ID must be a positive number" << endl;
        return false;
    }
    if (firstName.empty() || lastName.empty())
    {
        cout << "Customer not added: first and last name are required" << endl;
        return false;
    }
    if (email.find('@') == string::npos)
    {
        cout << "Customer not added: email is not valid" << endl;
        return false;
    }
    if (d.customerExists(customerID))
    {
        cout << "Customer not added: ID " << customerID << " already exists" << endl;
        return false;
    }
    if (!d.addCustomer(customerID, firstName, lastName, email, phone))
    {
        cout << "Customer not added" << endl;
        return false;
    }
    cout << "Added customer " << firstName << " " << lastName << endl;
    return true;
}

bool Business::addCustomer(Customer& customer)
{
    return addCustomer(
        customer.getCustomerID(),
        customer.getFirstName(),
        customer.getLastName(),
        customer.getEmail(),
        customer.getPhone()
    );
}

void Business::showCustomers()
{
    d.showCustomers();
}

void Business::deleteCustomer(int customerID)
{
    if (!d.customerExists(customerID))
    {
        cout << "No customer with ID " << customerID << endl;
        return;
    }
    if (d.countActiveReservations(customerID) > 0)
    {
        cout << "Customer " << customerID << " not deleted: they still have active reservations" << endl;
        return;
    }
    d.deleteCustomer(customerID);
    cout << "Deleted customer " << customerID << endl;
}

// Class Customer specific behaviour
// Constructor
Customer::Customer(int customerID,
                   const string& firstName,
                   const string& lastName,
                   const string& email,
                   const string& phone)
                   :customerID(customerID),
                    firstName(firstName),
                    lastName(lastName),
                    email(email),
                    phone(phone)
                   {}

// setters and getters
int Customer::getCustomerID() const {
    return customerID;
}

std::string Customer::getFirstName() const {
    return firstName;
}

std::string Customer::getLastName() const {
    return lastName;
}

std::string Customer::getFullName() const {
    return firstName + " " + lastName;
}

std::string Customer::getEmail() const {
    return email;
}

std::string Customer::getPhone() const {
    return phone;
}

void Customer::setEmail(const string& email) {
    this->email = email;
}

void Customer::setPhone(const string& phone) {
    this->phone = phone;
}

// ---------------- RESERVATION ----------------

// today's date in the same format the flights use (YYYY/MM/DD)
static string todaysDate()
{
    time_t now = time(nullptr);
    char buffer[11];
    strftime(buffer, sizeof(buffer), "%Y/%m/%d", localtime(&now));
    return string(buffer);
}

// Business rules for booking: customer must exist, flight must exist, flight must have a free seat
int Business::bookFlight(int customerID, int flightID)
{
    if (!d.customerExists(customerID))
    {
        cout << "Booking refused: no customer with ID " << customerID << endl;
        return -1;
    }
    int seats = d.getAvailableSeats(flightID);
    if (seats < 0)
    {
        cout << "Booking refused: no flight with ID " << flightID << endl;
        return -1;
    }
    if (seats == 0)
    {
        cout << "Booking refused: flight " << flightID << " is full" << endl;
        return -1;
    }
    int reservationID = d.addReservation(customerID, flightID, todaysDate());
    if (reservationID < 0)
    {
        cout << "Booking failed" << endl;
        return -1;
    }
    cout << "Booked reservation " << reservationID
         << " (customer " << customerID << ", flight " << flightID << ")" << endl;
    return reservationID;
}

bool Business::cancelReservation(int reservationID)
{
    string status = d.getReservationStatus(reservationID);
    if (status.empty())
    {
        cout << "Cancel refused: no reservation with ID " << reservationID << endl;
        return false;
    }
    if (status == "CANCELLED")
    {
        cout << "Cancel refused: reservation " << reservationID << " is already cancelled" << endl;
        return false;
    }
    bool wasPaid = (d.getPaymentStatus(reservationID) == "PAID");
    double paidAmount = d.getPaymentAmount(reservationID);
    if (!d.cancelReservation(reservationID))
    {
        cout << "Cancel failed" << endl;
        return false;
    }
    cout << "Cancelled reservation " << reservationID << endl;
    if (wasPaid)
    {
        cout << "Refunded $" << fixed << setprecision(2) << paidAmount << endl;
    }
    return true;
}

void Business::showReservations()
{
    d.showReservations();
}

void Business::showCustomerReservations(int customerID)
{
    if (!d.customerExists(customerID))
    {
        cout << "No customer with ID " << customerID << endl;
        return;
    }
    d.showReservationsForCustomer(customerID);
}

// Class Reservation specific behaviour
// Constructor
Reservation::Reservation(int reservationID,
                         int customerID,
                         int flightID,
                         const string& bookingDate,
                         const string& status)
                         :reservationID(reservationID),
                          customerID(customerID),
                          flightID(flightID),
                          bookingDate(bookingDate),
                          status(status)
                         {}

// setters and getters
int Reservation::getReservationID() const {
    return reservationID;
}

int Reservation::getCustomerID() const {
    return customerID;
}

int Reservation::getFlightID() const {
    return flightID;
}

std::string Reservation::getBookingDate() const {
    return bookingDate;
}

std::string Reservation::getStatus() const {
    return status;
}

bool Reservation::isConfirmed() const {
    return status == "CONFIRMED";
}

void Reservation::cancel() {
    status = "CANCELLED";
}

// ---------------- PAYMENT ----------------

// card number must be 13-19 digits (spaces and dashes are allowed and ignored)
static string cleanCardNumber(const string& cardNumber)
{
    string digits = "";
    for (char c : cardNumber)
    {
        if (isdigit((unsigned char)c))
        {
            digits += c;
        }
        else if (c != ' ' && c != '-')
        {
            return ""; // letters or other symbols = invalid
        }
    }
    if (digits.length() < 13 || digits.length() > 19)
    {
        return "";
    }
    return digits;
}

// Business rules for paying: reservation must exist and be confirmed, can only be paid once,
// method must be CREDIT or DEBIT, card number must look valid. Amount = flight price.
int Business::payForReservation(int reservationID, const string& method, const string& cardNumber)
{
    string reservationStatus = d.getReservationStatus(reservationID);
    if (reservationStatus.empty())
    {
        cout << "Payment refused: no reservation with ID " << reservationID << endl;
        return -1;
    }
    if (reservationStatus != "CONFIRMED")
    {
        cout << "Payment refused: reservation " << reservationID << " is cancelled" << endl;
        return -1;
    }
    if (!d.getPaymentStatus(reservationID).empty())
    {
        cout << "Payment refused: reservation " << reservationID << " is already paid" << endl;
        return -1;
    }
    if (method != "CREDIT" && method != "DEBIT")
    {
        cout << "Payment refused: method must be CREDIT or DEBIT" << endl;
        return -1;
    }
    string digits = cleanCardNumber(cardNumber);
    if (digits.empty())
    {
        cout << "Payment refused: card number is not valid" << endl;
        return -1;
    }

    double amount = d.getFlightPriceForReservation(reservationID);
    // TODO (Promotion part): apply a discount to amount here
    string last4 = digits.substr(digits.length() - 4);

    int paymentID = d.addPayment(reservationID, amount, method, last4, todaysDate());
    if (paymentID < 0)
    {
        cout << "Payment failed" << endl;
        return -1;
    }
    cout << "Payment " << paymentID << ": charged $" << fixed << setprecision(2) << amount
         << " to " << method << " card ending " << last4
         << " for reservation " << reservationID << endl;
    return paymentID;
}

void Business::showPayments()
{
    d.showPayments();
}

// Class Payment specific behaviour
// Constructor
Payment::Payment(int paymentID,
                 int reservationID,
                 double amount,
                 const string& method,
                 const string& cardLast4,
                 const string& paymentDate,
                 const string& status)
                 :paymentID(paymentID),
                  reservationID(reservationID),
                  amount(amount),
                  method(method),
                  cardLast4(cardLast4),
                  paymentDate(paymentDate),
                  status(status)
                 {}

// setters and getters
int Payment::getPaymentID() const {
    return paymentID;
}

int Payment::getReservationID() const {
    return reservationID;
}

double Payment::getAmount() const {
    return amount;
}

std::string Payment::getMethod() const {
    return method;
}

std::string Payment::getCardLast4() const {
    return cardLast4;
}

std::string Payment::getPaymentDate() const {
    return paymentDate;
}

std::string Payment::getStatus() const {
    return status;
}

bool Payment::isPaid() const {
    return status == "PAID";
}

void Payment::refund() {
    status = "REFUNDED";
}
