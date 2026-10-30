#include <iostream>
using namespace std;
#include "presentation_layer.h"

void Presentation::printTestData(){
    cout <<"Test data to be printed"<< endl;
}

void Presentation::testButtonClickAddFlight(){
    b.d.addFlight("Calgary", 155); // business object -> data object -> add flight
}

void Presentation::testButtonClickShowFlights(){
    b.d.showFlights();
}