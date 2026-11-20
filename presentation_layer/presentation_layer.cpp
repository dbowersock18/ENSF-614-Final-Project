#include <iostream>
using namespace std;
#include "presentation_layer.h"

void Presentation::testButtonClickAddFlight(
    int flightID,
    const string& airline,
    const string& origin,
    const string& destination,
    const string& date,
    double price,
    int totalSeats)
{
    b.addFlight(flightID, airline, origin, destination, date, price, totalSeats);
}

void Presentation::testButtonClickShowFlights(){
    b.showFlights();
    // TODO this method sholdnt directly access the data. it should call this method 
    // inside of the business logic (and it call the data)
}

void Presentation::testButtonDeleteLastFlight(){
    b.deleteLastEntry();
}

void Presentation::testButtonClickAddCustomer(
    int customerID,
    const string& firstName,
    const string& lastName,
    const string& email,
    const string& phone)
{
    b.addCustomer(customerID, firstName, lastName, email, phone);
}

void Presentation::testButtonClickShowCustomers(){
    b.showCustomers();
}

void Presentation::testButtonDeleteCustomer(int customerID){
    b.deleteCustomer(customerID);
}

void Presentation::testButtonClickBookFlight(int customerID, int flightID){
    b.bookFlight(customerID, flightID);
}

void Presentation::testButtonClickCancelReservation(int reservationID){
    b.cancelReservation(reservationID);
}

void Presentation::testButtonClickShowReservations(){
    b.showReservations();
}

void Presentation::testButtonClickShowCustomerReservations(int customerID){
    b.showCustomerReservations(customerID);
}

void Presentation::testButtonClickPayReservation(int reservationID, const string& method, const string& cardNumber){
    b.payForReservation(reservationID, method, cardNumber);
}

void Presentation::testButtonClickShowPayments(){
    b.showPayments();
}

void Presentation::testButtonClickPayReservationWithPromo(int reservationID, const string& method, const string& cardNumber, const string& promoCode){
    b.payForReservation(reservationID, method, cardNumber, promoCode);
}

void Presentation::testButtonClickAddPromotion(
    const string& code,
    const string& description,
    const string& discountType,
    double discountValue,
    const string& expiryDate,
    int maxUses)
{
    b.addPromotion(code, description, discountType, discountValue, expiryDate, maxUses);
}

void Presentation::testButtonClickDeactivatePromotion(const string& code){
    b.deactivatePromotion(code);
}

void Presentation::testButtonClickShowPromotions(){
    b.showPromotions();
}
