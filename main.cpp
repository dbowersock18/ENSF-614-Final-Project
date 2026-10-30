#include <iostream>
using namespace std;

// Inclusions of the presentation layer
// Workflow should be main -> presentation layer -> business layer -> data layer per reqiurements for 3 layer data strategy
#include "presentation_layer/presentation_layer.h"

int main() {
    // ENTRY POINT TO PROGRAM
    cout << "Hello, World!" << endl;
    // Call to presentation layer
    Presentation p;
    p.b.d.clearFlights(); // clears flight from the database for testing purposes
    p.testButtonClickAddFlight("Calgary", 200);
    p.testButtonClickAddFlight("Edmonton", 30);
    p.testButtonClickShowFlights();
    p.testButtonDeleteLastFlight();
    p.testButtonClickShowFlights();
    return 0;
}

// CMD TEXT STRING FOR DYLAN DO NOT DELETE
// g++ main.cpp business_logic_layer/business_logic_layer.cpp data_layer/data_layer.cpp presentation_layer/presentation_layer.cpp sqlite3.o -o app.exe
// ./app.exe