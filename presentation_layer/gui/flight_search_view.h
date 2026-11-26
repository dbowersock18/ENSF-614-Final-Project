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

    // Returns the selected flight, or nullptr if no valid flight is selected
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

    std::vector<Flight> results;

    // Searches the temporary sample flight data
    void submitSearch();

    // Displays the provided flights in the results table
    void displayFlights(const std::vector<Flight>& flights);
};

#endif