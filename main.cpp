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
    p.b.d.clearPayments(); // payments point at reservations, so clear them first
    p.b.d.clearReservations(); // reservations point at flights/customers, so clear them next
    p.b.d.clearPromotions(); // clears promo codes for testing purposes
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

    // Reservation tests
    p.testButtonClickAddFlight(003,"Air Canada","Calgary","Vancouver","2026/12/01",250,1); // only 1 seat
    p.testButtonClickBookFlight(1, 3);    // ok: takes the only seat
    p.testButtonClickBookFlight(1, 3);    // refused: flight full
    p.testButtonClickBookFlight(99, 1);   // refused: unknown customer
    p.testButtonClickBookFlight(1, 42);   // refused: unknown flight
    p.testButtonClickBookFlight(1, 1);    // ok
    p.testButtonDeleteCustomer(1);        // refused: customer has active reservations
    p.testButtonClickShowReservations();
    p.testButtonClickCancelReservation(1); // ok: seat on flight 3 is freed
    p.testButtonClickCancelReservation(1); // refused: already cancelled
    p.testButtonClickCancelReservation(77); // refused: no such reservation
    p.testButtonClickShowCustomerReservations(1);
    p.testButtonClickShowFlights();       // flight 3 back to 1 seat, flight 1 down to 99

    // Payment tests
    p.testButtonClickPayReservation(2, "CREDIT", "4111 1111 1111 1111"); // ok: $400 for flight 1
    p.testButtonClickPayReservation(2, "CREDIT", "4111111111111111");    // refused: already paid
    p.testButtonClickPayReservation(1, "CREDIT", "4111111111111111");    // refused: reservation cancelled
    p.testButtonClickPayReservation(99, "CREDIT", "4111111111111111");   // refused: no such reservation
    p.testButtonClickBookFlight(1, 3);                                   // reservation 3 on flight 3
    p.testButtonClickPayReservation(3, "BITCOIN", "4111111111111111");   // refused: bad method
    p.testButtonClickPayReservation(3, "DEBIT", "1234");                 // refused: bad card number
    p.testButtonClickPayReservation(3, "DEBIT", "5500-0000-0000-0004");  // ok: $250
    p.testButtonClickShowPayments();
    p.testButtonClickCancelReservation(3); // cancels, frees the seat and refunds $250
    p.testButtonClickShowPayments();       // payment 2 now REFUNDED

    // Promotion tests
    p.testButtonClickAddPromotion("SAVE10", "10% off any flight", "PERCENT", 10, "2027/12/31", 100); // ok
    p.testButtonClickAddPromotion("FIFTY", "$50 off, one use only", "FIXED", 50, "2027/06/30", 1);   // ok
    p.testButtonClickAddPromotion("SPRING", "Spring sale", "PERCENT", 15, "2027/04/30", 5);          // ok (deactivated below)
    p.testButtonClickAddPromotion("OLD", "Expired sale", "PERCENT", 20, "2025/01/01", 5);            // refused: expiry in the past
    p.testButtonClickAddPromotion("HUGE", "Too generous", "PERCENT", 150, "2027/01/01", 5);          // refused: over 100%
    p.testButtonClickAddPromotion("save10", "Duplicate", "PERCENT", 5, "2027/01/01", 5);             // refused: SAVE10 already exists
    p.testButtonClickDeactivatePromotion("SPRING");
    p.testButtonClickShowPromotions();

    p.testButtonClickBookFlight(1, 3);                                                     // reservation 4 on flight 3 ($250)
    p.testButtonClickPayReservationWithPromo(4, "CREDIT", "4111111111111111", "NOPE");     // refused: unknown code
    p.testButtonClickPayReservationWithPromo(4, "CREDIT", "4111111111111111", "SPRING");   // refused: deactivated
    p.testButtonClickPayReservationWithPromo(4, "CREDIT", "4111111111111111", "FIFTY");    // ok: $250 - $50 = $200
    p.testButtonClickBookFlight(1, 1);                                                     // reservation 5 on flight 1 ($400)
    p.testButtonClickPayReservationWithPromo(5, "CREDIT", "4111111111111111", "FIFTY");    // refused: FIFTY fully used
    p.testButtonClickPayReservationWithPromo(5, "DEBIT", "5500000000000004", "save10");    // ok: $400 - $40 = $360 (code is case-insensitive)
    p.testButtonClickShowPayments();
    p.testButtonClickShowPromotions();     // FIFTY 1 / 1, SAVE10 1 / 100
    p.testButtonClickCancelReservation(4); // refunds $200 and gives the FIFTY use back
    p.testButtonClickShowPromotions();     // FIFTY back to 0 / 1
    return 0;
}

// CMD TEXT STRING FOR DYLAN DO NOT DELETE
// g++ main.cpp business_logic_layer/business_logic_layer.cpp data_layer/data_layer.cpp presentation_layer/presentation_layer.cpp sqlite3.o -o app.exe
// ./app.exe