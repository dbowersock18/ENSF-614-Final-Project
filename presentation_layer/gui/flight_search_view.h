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

    void submitSearch();
};

#endif