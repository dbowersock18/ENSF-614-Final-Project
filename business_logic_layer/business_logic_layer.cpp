#include <iostream>
using namespace std;

#include <string>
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
