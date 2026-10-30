#include <iostream>
using namespace std;
#include "presentation_layer.h"

void Presentation::testButtonClickAddFlight(const string& name, int price){
    b.addFlight(name, price); // business object -> data object -> add flight
    // TODO this method sholdnt directly access the data. it should call this method 
    // inside of the business logic (and it call the data)
}

void Presentation::testButtonClickShowFlights(){
    b.showFlights();
    // TODO this method sholdnt directly access the data. it should call this method 
    // inside of the business logic (and it call the data)
}

void Presentation::testButtonDeleteLastFlight(){
    b.deleteLastEntry();
}