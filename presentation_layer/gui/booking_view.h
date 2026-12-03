#ifndef BOOKING_VIEW_H
#define BOOKING_VIEW_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>

#include "business_logic_layer.h"


class BookingView : public QWidget
{
public:
    BookingView(Business &business);

    // Receives both the selected flight and the
    // customer who is currently logged in.
    void setFlight(
        Flight f,
        int customerID
    );

    QPushButton *backButton;
    QPushButton *paymentButton;

    int reservationID;
    double price;


private:
    Business &business;

    int flightID;

    // Customer associated with the current login.
    int customerID;

    QLabel *flightLabel;

    QPushButton *bookButton;

    void createReservation();
};


#endif