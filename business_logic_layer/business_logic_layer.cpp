#include <iostream>
using namespace std;

#include "business_logic_layer.h"

void Business::deleteLastEntry(){
    d.deleteLastFlight();
    // TODO add logic here that tells if the database is empty
    cout << "Deleted last flight" << endl;
}

void Business::addFlight(const string& name, int price){
    d.addFlight(name, price);
}

void Business::showFlights(){
    d.showFlights();
}