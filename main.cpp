#include <iostream>
#include <string>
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
    p.testButtonClickAddFlight(001,"WestJet","Calgary","Edmonton","2026/11/06",400,100);
    p.testButtonClickAddFlight(002,"WestJet","Edmonton","Calgary","2026/11/07",100,50);
    p.testButtonClickShowFlights();
    p.testButtonDeleteLastFlight();
    p.testButtonClickShowFlights();

    // Customer tests
    p.b.d.clearCustomers(); // clears customers from the database for testing purposes
    p.testButtonClickAddCustomer(1,"Jane","Doe","jane@example.com","403-555-0101");
    p.testButtonClickAddCustomer(2,"Liam","O'Brien","liam@example.com","587-555-0199");
    p.testButtonClickAddCustomer(1,"Dup","Licate","dup@example.com","");   // rejected: duplicate ID
    p.testButtonClickAddCustomer(3,"Bad","Email","not-an-email","");       // rejected: invalid email
    p.testButtonClickShowCustomers();
    p.testButtonDeleteCustomer(2);
    p.testButtonClickShowCustomers();
    return 0;
}

// CMD TEXT STRING FOR DYLAN DO NOT DELETE
// g++ main.cpp business_logic_layer/business_logic_layer.cpp data_layer/data_layer.cpp presentation_layer/presentation_layer.cpp sqlite3.o -o app.exe
// ./app.exe