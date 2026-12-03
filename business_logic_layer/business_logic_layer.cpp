#include <iostream>
using namespace std;

#include <string>
#include <vector>
#include <ctime>
#include <cctype>
#include <iomanip>
#include <cmath>

#include "business_logic_layer.h"

static bool isValidDate(const string &date);

// Times use the 24-hour HH:mm format.
static bool isValidTime(const string &time)
{
    if (time.length() != 5 || time[2] != ':')
        return false;
    for (int i : {0, 1, 3, 4})
    {
        if (!isdigit((unsigned char)time[i]))
            return false;
    }
    return stoi(time.substr(0, 2)) < 24 && stoi(time.substr(3, 2)) < 60;
}

// ---------------- FLIGHT ----------------

void Business::deleteLastEntry()
{
    d.deleteLastFlight();

    // TODO add logic here that tells if the database is empty
    cout << "Deleted last flight" << endl;
}

bool Business::addFlight(
    int flightID,
    const string &airline,
    const string &origin,
    const string &destination,
    const string &date,
    double price,
    int totalSeats,
    const string &departureTime,
    const string &arrivalTime)
{
    if (!isValidTime(departureTime) || !isValidTime(arrivalTime))
    {
        cout << "Flight not added: times must use HH:mm (00:00 to 23:59)" << endl;
        return false;
    }
    int availableSeats = totalSeats;

    return d.addFlight(
        flightID,
        airline,
        origin,
        destination,
        date,
        price,
        totalSeats,
        availableSeats,
        departureTime,
        arrivalTime);
}

bool Business::addFlight(Flight &flight)
{
    int flightID = flight.getFlightID();
    string airline = flight.getAirline();
    string origin = flight.getOrigin();
    string destination = flight.getDestination();
    string date = flight.getDate();
    string departureTime = flight.getDepartureTime();
    string arrivalTime = flight.getArrivalTime();
    double price = flight.getPrice();
    int totalSeats = flight.getTotalSeats();
    int availableSeats = flight.getAvailableSeats();

    if (!isValidTime(departureTime) || !isValidTime(arrivalTime))
    {
        cout << "Flight not added: times must use HH:mm (00:00 to 23:59)" << endl;
        return false;
    }

    return d.addFlight(
        flightID,
        airline,
        origin,
        destination,
        date,
        price,
        totalSeats,
        availableSeats,
        departureTime,
        arrivalTime);
}

void Business::showFlights()
{
    d.showFlights();
}

// Search for flights through the data layer.
// Data returns FlightRecord objects.
// Business converts them into Flight domain objects.
vector<Flight> Business::searchFlights(
    const string &origin,
    const string &destination,
    const string &date,
    const string &airline)
{
    vector<FlightRecord> records =
        d.searchFlights(
            origin,
            destination,
            date,
            airline);

    vector<Flight> flights;

    for (const FlightRecord &record : records)
    {
        flights.push_back(
            Flight(
                record.flightID,
                record.airline,
                record.origin,
                record.destination,
                record.date,
                record.price,
                record.totalSeats,
                record.availableSeats,
                record.departureTime,
                record.arrivalTime));
    }

    return flights;
}

// Constructor used when creating a NEW flight.
// All seats start as available.
Flight::Flight(
    int flightID,
    const string &airline,
    const string &origin,
    const string &destination,
    const string &date,
    double price,
    int totalSeats,
    const string &departureTime,
    const string &arrivalTime)

    : flightID(flightID),
      airline(airline),
      origin(origin),
      destination(destination),
      date(date),
      departureTime(departureTime),
      arrivalTime(arrivalTime),
      price(price),
      totalSeats(totalSeats),
      availableSeats(totalSeats)
{
}

// Constructor used when loading an EXISTING flight
// from the database.
// Preserves the actual available-seat count.
Flight::Flight(
    int flightID,
    const string &airline,
    const string &origin,
    const string &destination,
    const string &date,
    double price,
    int totalSeats,
    int availableSeats,
    const string &departureTime,
    const string &arrivalTime)

    : flightID(flightID),
      airline(airline),
      origin(origin),
      destination(destination),
      date(date),
      departureTime(departureTime),
      arrivalTime(arrivalTime),
      price(price),
      totalSeats(totalSeats),
      availableSeats(availableSeats)
{
}

// Flight getters

int Flight::getFlightID() const
{
    return flightID;
}

string Flight::getAirline() const
{
    return airline;
}

string Flight::getOrigin() const
{
    return origin;
}

string Flight::getDestination() const
{
    return destination;
}

string Flight::getDate() const
{
    return date;
}

string Flight::getDepartureTime() const
{
    return departureTime;
}

string Flight::getArrivalTime() const
{
    return arrivalTime;
}

double Flight::getPrice() const
{
    return price;
}

int Flight::getTotalSeats() const
{
    return totalSeats;
}

int Flight::getAvailableSeats() const
{
    return availableSeats;
}

// ---------------- CUSTOMER ----------------

// Business rules for a customer before it reaches the database
bool Business::addCustomer(
    int customerID,
    const string &firstName,
    const string &lastName,
    const string &email,
    const string &phone)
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
        cout << "Customer not added: ID "
             << customerID
             << " already exists"
             << endl;

        return false;
    }

    if (!d.addCustomer(
            customerID,
            firstName,
            lastName,
            email,
            phone))
    {
        cout << "Customer not added" << endl;
        return false;
    }

    cout << "Added customer "
         << firstName
         << " "
         << lastName
         << endl;

    return true;
}

bool Business::addCustomer(Customer &customer)
{
    return addCustomer(
        customer.getCustomerID(),
        customer.getFirstName(),
        customer.getLastName(),
        customer.getEmail(),
        customer.getPhone());
}

void Business::showCustomers()
{
    d.showCustomers();
}

bool Business::updateCustomer(
    int customerID,
    const string &firstName,
    const string &lastName,
    const string &email,
    const string &phone)
{
    // Customer must already exist
    if (!d.customerExists(customerID))
    {
        cout << "Customer not updated: no customer with ID "
             << customerID
             << endl;

        return false;
    }

    // First and last name are required
    if (firstName.empty() || lastName.empty())
    {
        cout << "Customer not updated: first and last name are required"
             << endl;

        return false;
    }

    // Basic email validation
    if (email.find('@') == string::npos)
    {
        cout << "Customer not updated: email is not valid"
             << endl;

        return false;
    }

    // Send validated information to the data layer
    if (!d.updateCustomer(
            customerID,
            firstName,
            lastName,
            email,
            phone))
    {
        cout << "Customer not updated"
             << endl;

        return false;
    }

    cout << "Updated customer "
         << customerID
         << ": "
         << firstName
         << " "
         << lastName
         << endl;

    return true;
}

void Business::deleteCustomer(int customerID)
{
    if (!d.customerExists(customerID))
    {
        cout << "No customer with ID "
             << customerID
             << endl;

        return;
    }

    if (d.countActiveReservations(customerID) > 0)
    {
        cout << "Customer "
             << customerID
             << " not deleted: they still have active reservations"
             << endl;

        return;
    }

    d.deleteCustomer(customerID);

    cout << "Deleted customer "
         << customerID
         << endl;
}

// Customer Constructor

Customer::Customer(
    int customerID,
    const string &firstName,
    const string &lastName,
    const string &email,
    const string &phone)

    : customerID(customerID),
      firstName(firstName),
      lastName(lastName),
      email(email),
      phone(phone)
{
}

// Customer getters/setters

int Customer::getCustomerID() const
{
    return customerID;
}

string Customer::getFirstName() const
{
    return firstName;
}

string Customer::getLastName() const
{
    return lastName;
}

string Customer::getFullName() const
{
    return firstName + " " + lastName;
}

string Customer::getEmail() const
{
    return email;
}

string Customer::getPhone() const
{
    return phone;
}

void Customer::setEmail(const string &email)
{
    this->email = email;
}

void Customer::setPhone(const string &phone)
{
    this->phone = phone;
}

// ---------------- RESERVATION ----------------

// Today's date in YYYY/MM/DD format
static string todaysDate()
{
    time_t now = time(nullptr);

    char buffer[11];

    strftime(
        buffer,
        sizeof(buffer),
        "%Y/%m/%d",
        localtime(&now));

    return string(buffer);
}

bool Business::getMonthlyPromotionForDisplay(
    int customerID,
    MonthlyPromotionRecord &promotion)
{
    if (customerID <= 0)
    {
        return false;
    }

    if (!d.customerExists(customerID))
    {
        cout << "Monthly promotion unavailable: "
             << "customer "
             << customerID
             << " does not exist"
             << endl;

        return false;
    }

    // Get the actual current date.
    string actualDate =
        todaysDate();

    // Simulate the first day of the current month.
    //
    // Example:
    // actualDate    = 2026/11/20
    // simulatedDate = 2026/11/01
    string simulatedDate =
        actualDate.substr(0, 8) +
        "01";

    return d.getMonthlyPromotionForDisplay(
        customerID,
        simulatedDate,
        promotion);
}

// Business rules for booking:
// customer must exist,
// flight must exist,
// flight must have a free seat.
int Business::bookFlight(
    int customerID,
    int flightID)
{
    if (!d.customerExists(customerID))
    {
        cout << "Booking refused: no customer with ID "
             << customerID
             << endl;

        return -1;
    }

    int seats = d.getAvailableSeats(flightID);

    if (seats < 0)
    {
        cout << "Booking refused: no flight with ID "
             << flightID
             << endl;

        return -1;
    }

    if (seats == 0)
    {
        cout << "Booking refused: flight "
             << flightID
             << " is full"
             << endl;

        return -1;
    }

    int reservationID =
        d.addReservation(
            customerID,
            flightID,
            todaysDate());

    if (reservationID < 0)
    {
        cout << "Booking failed" << endl;
        return -1;
    }

    cout << "Booked reservation "
         << reservationID
         << " (customer "
         << customerID
         << ", flight "
         << flightID
         << ")"
         << endl;

    return reservationID;
}

bool Business::updateFlight(
    int flightID,
    const string &airline,
    const string &origin,
    const string &destination,
    const string &date,
    double price,
    int totalSeats,
    const string &departureTime,
    const string &arrivalTime)
{
    if (!isValidTime(departureTime) || !isValidTime(arrivalTime))
    {
        cout << "Flight not updated: times must use HH:mm (00:00 to 23:59)" << endl;
        return false;
    }

    // Validate flight ID
    if (flightID <= 0)
    {
        cout << "Flight not updated: flight ID must be positive"
             << endl;

        return false;
    }

    // Airline is required
    if (airline.empty())
    {
        cout << "Flight not updated: airline is required"
             << endl;

        return false;
    }

    // Origin and destination are required
    if (origin.empty() || destination.empty())
    {
        cout << "Flight not updated: origin and destination are required"
             << endl;

        return false;
    }

    // Origin and destination should not be the same
    if (origin == destination)
    {
        cout << "Flight not updated: origin and destination cannot be the same"
             << endl;

        return false;
    }

    // Date is required
    if (date.empty())
    {
        cout << "Flight not updated: date is required"
             << endl;

        return false;
    }

    // Price must be positive
    if (price <= 0)
    {
        cout << "Flight not updated: price must be greater than 0"
             << endl;

        return false;
    }

    // Flight must have at least one seat
    if (totalSeats <= 0)
    {
        cout << "Flight not updated: total seats must be greater than 0"
             << endl;

        return false;
    }

    bool updated =
        d.updateFlight(
            flightID,
            airline,
            origin,
            destination,
            date,
            price,
            totalSeats,
            departureTime,
            arrivalTime);

    if (!updated)
    {
        cout << "Flight "
             << flightID
             << " could not be updated. "
             << "The flight may not exist, or the new capacity "
             << "may be below the number of booked seats."
             << endl;

        return false;
    }

    cout << "Updated flight "
         << flightID
         << endl;

    return true;
}

bool Business::deleteFlight(int flightID)
{
    if (flightID <= 0)
    {
        cout << "Flight not deleted: flight ID must be positive"
             << endl;

        return false;
    }

    if (!d.deleteFlight(flightID))
    {
        cout << "Flight "
             << flightID
             << " could not be deleted. "
             << "The flight may not exist or it may have reservation history."
             << endl;

        return false;
    }

    cout << "Deleted flight "
         << flightID
         << endl;

    return true;
}

bool Business::cancelReservation(int reservationID)
{
    string status =
        d.getReservationStatus(reservationID);

    if (status.empty())
    {
        cout << "Cancel refused: no reservation with ID "
             << reservationID
             << endl;

        return false;
    }

    if (status == "CANCELLED")
    {
        cout << "Cancel refused: reservation "
             << reservationID
             << " is already cancelled"
             << endl;

        return false;
    }

    bool wasPaid =
        (d.getPaymentStatus(reservationID) == "PAID");

    double paidAmount =
        d.getPaymentAmount(reservationID);

    if (!d.cancelReservation(reservationID))
    {
        cout << "Cancel failed" << endl;
        return false;
    }

    cout << "Cancelled reservation "
         << reservationID
         << endl;

    if (wasPaid)
    {
        cout << "Refunded $"
             << fixed
             << setprecision(2)
             << paidAmount
             << endl;
    }

    return true;
}

bool Business::customerExists(int customerID)
{
    return customerID > 0 && d.customerExists(customerID);
}

bool Business::modifyReservation(
    int customerID, int reservationID, int newFlightID, string &error)
{
    error.clear();
    BookingConfirmationRecord reservation{};
    FlightRecord flight{};

    if (!d.getBookingConfirmation(reservationID, reservation) ||
        reservation.customerID != customerID)
    {
        error = "The reservation was not found for this customer.";
        return false;
    }

    if (reservation.reservationStatus != "CONFIRMED" ||
        reservation.flightID == newFlightID)
    {
        error = "Select an active reservation and a different flight.";
        return false;
    }

    if (!d.getFlight(newFlightID, flight) || flight.availableSeats <= 0)
    {
        error = "The replacement flight is unavailable or full.";
        return false;
    }

    string today = todaysDate();
    if (!isValidDate(reservation.flightDate) || !isValidDate(flight.date) ||
        reservation.flightDate < today || flight.date < today)
    {
        error = "Both flights must have valid dates today or in the future.";
        return false;
    }

    if (!isfinite(flight.price) || flight.price <= 0)
    {
        error = "The replacement flight fare is invalid.";
        return false;
    }

    if (!d.modifyReservation(reservationID, reservation.flightID, newFlightID))
    {
        error = "The change could not be saved. No changes were made.";
        return false;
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
        cout << "No customer with ID "
             << customerID
             << endl;

        return;
    }

    d.showReservationsForCustomer(customerID);
}

vector<ReservationRecord> Business::getCustomerReservations(
    int customerID)
{
    vector<ReservationRecord> reservations;

    // Customer must exist
    if (!d.customerExists(customerID))
    {
        cout << "No customer with ID "
             << customerID
             << endl;

        return reservations;
    }

    // Retrieve reservation information
    // from the data layer
    reservations =
        d.getReservationsForCustomer(
            customerID);

    return reservations;
}

bool Business::getBookingConfirmation(
    int reservationID,
    BookingConfirmationRecord &confirmation)
{
    // Reservation ID must be valid
    if (reservationID <= 0)
    {
        cout << "Booking confirmation unavailable: "
             << "invalid reservation ID"
             << endl;

        return false;
    }

    // Make sure the reservation exists
    string reservationStatus =
        d.getReservationStatus(
            reservationID);

    if (reservationStatus.empty())
    {
        cout << "Booking confirmation unavailable: "
             << "no reservation with ID "
             << reservationID
             << endl;

        return false;
    }

    // Ask the data layer for the complete confirmation
    if (
        !d.getBookingConfirmation(
            reservationID,
            confirmation))
    {
        cout << "Booking confirmation could not be retrieved"
             << endl;

        return false;
    }

    return true;
}

// Reservation constructor

Reservation::Reservation(
    int reservationID,
    int customerID,
    int flightID,
    const string &bookingDate,
    const string &status)

    : reservationID(reservationID),
      customerID(customerID),
      flightID(flightID),
      bookingDate(bookingDate),
      status(status)
{
}

// Reservation getters/setters

int Reservation::getReservationID() const
{
    return reservationID;
}

int Reservation::getCustomerID() const
{
    return customerID;
}

int Reservation::getFlightID() const
{
    return flightID;
}

string Reservation::getBookingDate() const
{
    return bookingDate;
}

string Reservation::getStatus() const
{
    return status;
}

bool Reservation::isConfirmed() const
{
    return status == "CONFIRMED";
}

void Reservation::cancel()
{
    status = "CANCELLED";
}

// ---------------- PAYMENT ----------------

// Card number must contain 13-19 digits.
// Spaces and dashes are allowed.
static string cleanCardNumber(
    const string &cardNumber)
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
            return "";
        }
    }

    if (
        digits.length() < 13 ||
        digits.length() > 19)
    {
        return "";
    }

    return digits;
}

// Promo codes are case-insensitive
static string toUpper(const string &text)
{
    string result = text;

    for (char &c : result)
    {
        c =
            (char)toupper(
                (unsigned char)c);
    }

    return result;
}

// Business rules for paying
int Business::payForReservation(
    int reservationID,
    const string &method,
    const string &cardNumber,
    const string &promoCode)
{
    string reservationStatus =
        d.getReservationStatus(reservationID);

    if (reservationStatus.empty())
    {
        cout << "Payment refused: no reservation with ID "
             << reservationID
             << endl;

        return -1;
    }

    if (reservationStatus != "CONFIRMED")
    {
        cout << "Payment refused: reservation "
             << reservationID
             << " is cancelled"
             << endl;

        return -1;
    }

    if (!d.getPaymentStatus(reservationID).empty())
    {
        cout << "Payment refused: reservation "
             << reservationID
             << " is already paid"
             << endl;

        return -1;
    }

    if (
        method != "CREDIT" &&
        method != "DEBIT")
    {
        cout << "Payment refused: method must be CREDIT or DEBIT"
             << endl;

        return -1;
    }

    string digits =
        cleanCardNumber(cardNumber);

    if (digits.empty())
    {
        cout << "Payment refused: card number is not valid"
             << endl;

        return -1;
    }

    double price =
        d.getFlightPriceForReservation(
            reservationID);

    double discount = 0;

    string code =
        toUpper(promoCode);

    // If a promo code was supplied, validate it.
    if (!code.empty())
    {
        string description;
        string discountType;
        string expiryDate;

        double discountValue;

        int maxUses;
        int timesUsed;

        bool active;

        if (!d.getPromotion(
                code,
                description,
                discountType,
                discountValue,
                expiryDate,
                maxUses,
                timesUsed,
                active))
        {
            cout << "Payment refused: promo code "
                 << code
                 << " does not exist"
                 << endl;

            return -1;
        }

        Promotion promo(
            code,
            description,
            discountType,
            discountValue,
            expiryDate,
            maxUses,
            timesUsed,
            active);

        if (!promo.isActive())
        {
            cout << "Payment refused: promo code "
                 << code
                 << " is no longer active"
                 << endl;

            return -1;
        }

        if (promo.isExpired(todaysDate()))
        {
            cout << "Payment refused: promo code "
                 << code
                 << " expired on "
                 << promo.getExpiryDate()
                 << endl;

            return -1;
        }

        if (!promo.hasUsesLeft())
        {
            cout << "Payment refused: promo code "
                 << code
                 << " has been fully used"
                 << endl;

            return -1;
        }

        discount =
            promo.discountFor(price);
    }

    double amount =
        price - discount;

    string last4 =
        digits.substr(
            digits.length() - 4);

    int paymentID =
        d.addPayment(
            reservationID,
            amount,
            method,
            last4,
            todaysDate(),
            code,
            discount);

    if (paymentID < 0)
    {
        cout << "Payment failed" << endl;
        return -1;
    }

    cout << "Payment "
         << paymentID
         << ": charged $"
         << fixed
         << setprecision(2)
         << amount;

    if (discount > 0)
    {
        cout << " ($"
             << price
             << " - $"
             << discount
             << " with "
             << code
             << ")";
    }

    cout << " to "
         << method
         << " card ending "
         << last4
         << " for reservation "
         << reservationID
         << endl;

    return paymentID;
}

void Business::showPayments()
{
    d.showPayments();
}

// Payment constructor

Payment::Payment(
    int paymentID,
    int reservationID,
    double amount,
    const string &method,
    const string &cardLast4,
    const string &paymentDate,
    const string &status)

    : paymentID(paymentID),
      reservationID(reservationID),
      amount(amount),
      method(method),
      cardLast4(cardLast4),
      paymentDate(paymentDate),
      status(status)
{
}

// Payment getters/setters

int Payment::getPaymentID() const
{
    return paymentID;
}

int Payment::getReservationID() const
{
    return reservationID;
}

double Payment::getAmount() const
{
    return amount;
}

string Payment::getMethod() const
{
    return method;
}

string Payment::getCardLast4() const
{
    return cardLast4;
}

string Payment::getPaymentDate() const
{
    return paymentDate;
}

string Payment::getStatus() const
{
    return status;
}

bool Payment::isPaid() const
{
    return status == "PAID";
}

void Payment::refund()
{
    status = "REFUNDED";
}

// ---------------- PROMOTION ----------------

// Date must look like YYYY/MM/DD
static bool isValidDate(const string &date)
{
    if (
        date.length() != 10 ||
        date[4] != '/' ||
        date[7] != '/')
    {
        return false;
    }

    for (int i : {0, 1, 2, 3, 5, 6, 8, 9})
    {
        if (!isdigit((unsigned char)date[i]))
        {
            return false;
        }
    }

    int month =
        stoi(date.substr(5, 2));

    int day =
        stoi(date.substr(8, 2));

    if (month < 1 || month > 12 || day < 1)
        return false;

    int year = stoi(date.substr(0, 4));
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0))
        days[1] = 29;
    return year > 0 && day <= days[month - 1];
}

// Business rules for creating a promotion
bool Business::addPromotion(
    const string &code,
    const string &description,
    const string &discountType,
    double discountValue,
    const string &expiryDate,
    int maxUses)
{
    string upperCode =
        toUpper(code);

    string upperType =
        toUpper(discountType);

    string dummyDesc;
    string dummyType;
    string dummyExpiry;

    double dummyValue;

    int dummyMax;
    int dummyUsed;

    bool dummyActive;

    if (upperCode.empty())
    {
        cout << "Promotion not added: code is required"
             << endl;

        return false;
    }

    if (
        upperType != "PERCENT" &&
        upperType != "FIXED")
    {
        cout << "Promotion "
             << upperCode
             << " not added: type must be PERCENT or FIXED"
             << endl;

        return false;
    }

    if (
        discountValue <= 0 ||
        (upperType == "PERCENT" &&
         discountValue > 100))
    {
        cout << "Promotion "
             << upperCode
             << " not added: discount must be above 0 "
                "(and at most 100 for PERCENT)"
             << endl;

        return false;
    }

    if (!isValidDate(expiryDate))
    {
        cout << "Promotion "
             << upperCode
             << " not added: expiry date must be YYYY/MM/DD"
             << endl;

        return false;
    }

    if (expiryDate < todaysDate())
    {
        cout << "Promotion "
             << upperCode
             << " not added: expiry date "
             << expiryDate
             << " is in the past"
             << endl;

        return false;
    }

    if (maxUses <= 0)
    {
        cout << "Promotion "
             << upperCode
             << " not added: max uses must be at least 1"
             << endl;

        return false;
    }

    if (
        d.getPromotion(
            upperCode,
            dummyDesc,
            dummyType,
            dummyValue,
            dummyExpiry,
            dummyMax,
            dummyUsed,
            dummyActive))
    {
        cout << "Promotion not added: code "
             << upperCode
             << " already exists"
             << endl;

        return false;
    }

    if (
        !d.addPromotion(
            upperCode,
            description,
            upperType,
            discountValue,
            expiryDate,
            maxUses))
    {
        cout << "Promotion not added"
             << endl;

        return false;
    }

    cout << "Added promotion "
         << upperCode
         << endl;

    return true;
}

bool Business::deactivatePromotion(
    const string &code)
{
    string upperCode =
        toUpper(code);

    if (!d.deactivatePromotion(upperCode))
    {
        cout << "No promotion with code "
             << upperCode
             << endl;

        return false;
    }

    cout << "Deactivated promotion "
         << upperCode
         << endl;

    return true;
}

void Business::showPromotions()
{
    d.showPromotions();
}

// Promotion constructor

Promotion::Promotion(
    const string &code,
    const string &description,
    const string &discountType,
    double discountValue,
    const string &expiryDate,
    int maxUses,
    int timesUsed,
    bool active)

    : code(code),
      description(description),
      discountType(discountType),
      discountValue(discountValue),
      expiryDate(expiryDate),
      maxUses(maxUses),
      timesUsed(timesUsed),
      active(active)
{
}

// Promotion getters

string Promotion::getCode() const
{
    return code;
}

string Promotion::getDescription() const
{
    return description;
}

string Promotion::getDiscountType() const
{
    return discountType;
}

double Promotion::getDiscountValue() const
{
    return discountValue;
}

string Promotion::getExpiryDate() const
{
    return expiryDate;
}

int Promotion::getMaxUses() const
{
    return maxUses;
}

int Promotion::getTimesUsed() const
{
    return timesUsed;
}

bool Promotion::isActive() const
{
    return active;
}

bool Promotion::isExpired(
    const string &today) const
{
    // Promotion remains valid ON the expiry date.
    return today > expiryDate;
}

bool Promotion::hasUsesLeft() const
{
    return timesUsed < maxUses;
}

double Promotion::discountFor(
    double price) const
{
    double discount;

    if (discountType == "PERCENT")
    {
        discount =
            price *
            discountValue /
            100.0;

        // Round to nearest cent
        discount =
            (long long)(discount * 100 + 0.5) / 100.0;
    }
    else
    {
        discount =
            discountValue;
    }

    // Never discount below $0
    return discount > price
               ? price
               : discount;
}

void Promotion::deactivate()
{
    active = false;
}
