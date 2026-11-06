#include "../business_logic_layer/business_logic_layer.h"

class Presentation
{
public:
    Business b;
    void testButtonClickAddFlight(
        int flightID,
        const string& airline,
        const string& origin,
        const string& destination,
        const string& date,
        double price,
        int totalSeats); // adds flight to database
    void testButtonClickShowFlights(); // shows all flights in SQL
    void testButtonDeleteLastFlight(); // deletes the last flight in sql
};