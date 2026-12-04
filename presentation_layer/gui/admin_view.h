#ifndef ADMIN_VIEW_H
#define ADMIN_VIEW_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>

#include "business_logic_layer.h"


class AdminView : public QWidget
{
public:
    AdminView(Business &business);

    QPushButton *backButton;

private:
    Business &business;


    // ---------------- FLIGHT TABLE ----------------

    QTableWidget *flightTable;

    void refreshFlights();


    // ---------------- ADD FLIGHT ----------------

    QLineEdit *idBox;
    QLineEdit *airlineBox;
    QLineEdit *originBox;
    QLineEdit *destinationBox;
    QLineEdit *dateBox;
    QLineEdit *departureTimeBox;
    QLineEdit *arrivalTimeBox;
    QLineEdit *priceBox;
    QLineEdit *seatsBox;


    // ---------------- UPDATE FLIGHT ----------------

    QLineEdit *updateIdBox;
    QLineEdit *updateAirlineBox;
    QLineEdit *updateOriginBox;
    QLineEdit *updateDestinationBox;
    QLineEdit *updateDateBox;
    QLineEdit *updateDepartureTimeBox;
    QLineEdit *updateArrivalTimeBox;
    QLineEdit *updatePriceBox;
    QLineEdit *updateSeatsBox;


    // ---------------- DELETE FLIGHT ----------------

    QLineEdit *deleteIdBox;


    // ---------------- METHODS ----------------

    void addFlight();

    void updateFlight();

    void removeFlight();
};

#endif