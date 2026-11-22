#ifndef BOOKING_VIEW_H
#define BOOKING_VIEW_H

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include "business_logic_layer.h"

class BookingView : public QWidget
{
public:
    BookingView(Business &business);
    void setFlight(Flight f);

    QPushButton *backButton;
    QPushButton *paymentButton;
    int reservationID;
    double price;

private:
    Business &business;
    int flightID;
    QLabel *flightLabel;
    QLineEdit *customerBox;
    QPushButton *bookButton;

    void createReservation();
};

#endif