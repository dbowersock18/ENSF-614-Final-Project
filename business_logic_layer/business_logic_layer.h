#include "../data_layer//data_layer.h"

class Business{
public:
    Data d;
    void deleteLastEntry(); // deletes the last entry in the database
    void addFlight(const string& name, int price); // add flight to database
    void showFlights(); // shows all flights in the database
};