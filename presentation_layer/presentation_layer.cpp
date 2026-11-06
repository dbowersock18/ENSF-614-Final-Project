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