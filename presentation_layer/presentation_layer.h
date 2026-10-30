#include "../business_logic_layer/business_logic_layer.h"

class Presentation
{
public:
    void printTestData(); // Method simluates the clicking of a button until the GUI is setup
    Business b;
    void testButtonClickAddFlight(); // Adds a tst flight to SQL
    void testButtonClickShowFlights(); // shows all flights in SQL
};