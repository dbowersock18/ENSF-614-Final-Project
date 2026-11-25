#include "booking_view.h"
#include <QFormLayout>
#include <QVBoxLayout>
#include <QMessageBox>

BookingView::BookingView(Business &business) : business(business)
{
    flightID = -1;
    reservationID = -1;
    price = 0;
    flightLabel = new QLabel;
    customerBox = new QLineEdit;
    bookButton = new QPushButton("Confirm Booking");
    paymentButton = new QPushButton("Continue to Payment");
    backButton = new QPushButton("Back to Search");

    QFormLayout *form = new QFormLayout;
    form->addRow("Customer ID:", customerBox);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(flightLabel);
    layout->addLayout(form);
    layout->addWidget(bookButton);
    layout->addWidget(paymentButton);
    layout->addStretch();
    layout->addWidget(backButton);

    connect(bookButton, &QPushButton::clicked, this, &BookingView::createReservation);
}

void BookingView::setFlight(Flight f)
{
    flightID = f.getFlightID();
    price = f.getPrice();
    flightLabel->setText("Flight " + QString::number(f.getFlightID()) + "\n" + QString::fromStdString(f.getAirline() + ": " + f.getOrigin() + " to " + f.getDestination()) + "\n" + "Date: " + QString::fromStdString(f.getDate()) + "\n" + "Price: $" + QString::number(f.getPrice()));
    customerBox->clear();
    bookButton->setEnabled(true);
    paymentButton->setEnabled(false);
}

void BookingView::createReservation()
{
    bool ok;
    int customerID = customerBox->text().toInt(&ok);
    if (!ok)
    {
        QMessageBox::warning(this, "Invalid Customer", "Please enter a customer ID number.");
        return;
    }

    reservationID = business.bookFlight(customerID, flightID);
    if (reservationID == -1)
    {
        QMessageBox::warning(this, "Booking Failed", "Could not book this flight. Check the customer ID, or the flight may be full.");
        return;
    }

    bookButton->setEnabled(false);
    paymentButton->setEnabled(true);
    QMessageBox::information(this, "Booking Created", "Reservation " + QString::number(reservationID) + " was created. Continue to payment.");
}