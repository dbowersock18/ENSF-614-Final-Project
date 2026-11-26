#ifndef FLIGHT_SEARCH_VIEW_H
#define FLIGHT_SEARCH_VIEW_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <vector>

#include "business_logic_layer.h"


class FlightSearchView : public QWidget
{
public:
    FlightSearchView(Business &business);

    // Returns the selected flight.
    // Returns nullptr if no flight is selected or the flight is full.
    Flight *selectedFlight();

    QPushButton *selectButton;
    QPushButton *backButton;

private:
    Business &business;

    QLineEdit *originBox;
    QLineEdit *destinationBox;
    QLineEdit *dateBox;
    QLineEdit *airlineBox;

    QTableWidget *resultsTable;

    // Stores the current flights displayed in the table.
    std::vector<Flight> results;

    // Searches the database using the values entered by the user.
    void submitSearch();

    // Displays a vector of flights in the results table.
    void displayFlights(const std::vector<Flight>& flights);
};


#endif