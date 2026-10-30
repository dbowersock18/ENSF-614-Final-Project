#include "../business_logic_layer/business_logic_layer.h"

class Presentation
{
public:
    Business b;
    void testButtonClickAddFlight(const string& name, int price); // Adds a tst flight to SQL
    void testButtonClickShowFlights(); // shows all flights in SQL
    void testButtonDeleteLastFlight(); // deletes the last flight in sql
};