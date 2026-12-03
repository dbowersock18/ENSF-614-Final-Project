#include <iostream>
#include <string>

using namespace std;

#include "business_logic_layer/business_logic_layer.h"

// MAIN'S JOB IS TO SET UP THE INTITAL DATABASE CONTENTS FOR DEMO PURPOSES.
// All other functionality is handled by the business logic layer and data layer and
// the interaction with the GUI
int main()
{
    cout << "========================================" << endl;
    cout << " Flight Reservation System Data Setup" << endl;
    cout << "========================================" << endl;


    Business business;


    // -------------------------------------------------------------------------
    // CLEAR EXISTING DEMO DATA
    //
    // Order matters because payments reference reservations,
    // and reservations reference customers/flights.
    // -------------------------------------------------------------------------

    business.d.clearPayments();
    business.d.clearReservations();
    business.d.clearPromotions();
    business.d.clearFlights();
    business.d.clearCustomers();


    // -------------------------------------------------------------------------
    // CUSTOMERS
    // -------------------------------------------------------------------------

    business.addCustomer(
        1,
        "Jane",
        "Doe",
        "jane@example.com",
        "403-555-0101"
    );


    business.addCustomer(
        2,
        "Liam",
        "O'Brien",
        "liam@example.com",
        "587-555-0199"
    );


    // -------------------------------------------------------------------------
    // FLIGHTS
    // -------------------------------------------------------------------------

    business.addFlight(
        1,
        "WestJet",
        "Calgary",
        "Edmonton",
        "2026/11/26",
        400.00,
        100,
        "08:00",
        "09:00"
    );


    business.addFlight(
        2,
        "WestJet",
        "Edmonton",
        "Calgary",
        "2026/11/27",
        150.00,
        50,
        "10:30",
        "11:30"
    );


    business.addFlight(
        3,
        "Air Canada",
        "Calgary",
        "Vancouver",
        "2026/12/01",
        250.00,
        100,
        "12:00",
        "12:30"
    );


    business.addFlight(
        4,
        "WestJet",
        "Calgary",
        "Vancouver",
        "2026/12/02",
        230.00,
        80,
        "15:00",
        "15:30"
    );


    business.addFlight(
        5,
        "Air Canada",
        "Edmonton",
        "Toronto",
        "2026/12/03",
        400.00,
        150,
        "09:00",
        "14:30"
    );


    business.addFlight(
        6,
        "Air Canada",
        "Calgary",
        "Toronto",
        "2026/12/05",
        450.00,
        120,
        "13:00",
        "18:30"
    );


    // -------------------------------------------------------------------------
    // SAMPLE RESERVATION
    //
    // This gives customer 1 something to see immediately under
    // "My Reservations".
    // -------------------------------------------------------------------------

    int reservationID =
        business.bookFlight(
            1,
            1
        );


    if (reservationID > 0)
    {
        cout << "Created sample reservation "
             << reservationID
             << endl;
    }


    // -------------------------------------------------------------------------
    // PROMOTIONS
    // -------------------------------------------------------------------------

    business.addPromotion(
        "SAVE10",
        "Save 10% on your next flight",
        "PERCENT",
        10,
        "2027/12/31",
        100
    );


    business.addPromotion(
        "FIFTY",
        "Save $50 on your next booking",
        "FIXED",
        50,
        "2027/12/31",
        100
    );


    business.addPromotion(
        "SPRING15",
        "Save 15% on selected flights",
        "PERCENT",
        15,
        "2027/12/31",
        100
    );


    // -------------------------------------------------------------------------
    // FINISHED
    // -------------------------------------------------------------------------

    cout << endl;
    cout << "Demo database populated successfully." << endl;
    cout << endl;

    cout << "Customer login:" << endl;
    cout << "  Username: customer" << endl;
    cout << "  Password: customer" << endl;
    cout << "  Customer ID: 1" << endl;

    cout << endl;

    cout << "Agent login:" << endl;
    cout << "  Username: agent" << endl;
    cout << "  Password: agent" << endl;

    cout << endl;

    cout << "Admin login:" << endl;
    cout << "  Username: admin" << endl;
    cout << "  Password: admin" << endl;

    cout << endl;

    return 0;
}