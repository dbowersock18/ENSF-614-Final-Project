#include "booking_view.h"

#include <QVBoxLayout>
#include <QMessageBox>


// -----------------------------------------------------------------------------
// CONSTRUCTOR
// -----------------------------------------------------------------------------

BookingView::BookingView(Business &business)
    : business(business)
{
    flightID = -1;

    customerID = -1;

    reservationID = -1;

    price = 0;


    flightLabel =
        new QLabel;


    bookButton =
        new QPushButton(
            "Confirm Booking"
        );


    paymentButton =
        new QPushButton(
            "Continue to Payment"
        );


    backButton =
        new QPushButton(
            "Back to Search"
        );


    // -------------------------------------------------------------------------
    // MAIN LAYOUT
    // -------------------------------------------------------------------------

    QVBoxLayout *layout =
        new QVBoxLayout(this);


    layout->addWidget(
        flightLabel
    );


    layout->addWidget(
        bookButton
    );


    layout->addWidget(
        paymentButton
    );


    layout->addStretch();


    layout->addWidget(
        backButton
    );


    // -------------------------------------------------------------------------
    // BUTTON CONNECTION
    // -------------------------------------------------------------------------

    connect(
        bookButton,
        &QPushButton::clicked,
        this,
        &BookingView::createReservation
    );
}


// -----------------------------------------------------------------------------
// SET SELECTED FLIGHT
// -----------------------------------------------------------------------------

void BookingView::setFlight(
    Flight f,
    int currentCustomerID)
{
    flightID =
        f.getFlightID();


    customerID =
        currentCustomerID;


    price =
        f.getPrice();


    // Reset reservation each time a new flight is selected
    reservationID = -1;


    flightLabel->setText(
        "Flight " +
        QString::number(
            f.getFlightID()
        ) +
        "\n" +

        QString::fromStdString(
            f.getAirline() +
            ": " +
            f.getOrigin() +
            " to " +
            f.getDestination()
        ) +
        "\n" +

        "Date: " +
        QString::fromStdString(
            f.getDate()
        ) +
        "\n" +

        "Departure: " +
        QString::fromStdString(f.getDepartureTime().empty() ? "Not set" : f.getDepartureTime()) +
        "\nArrival: " +
        QString::fromStdString(f.getArrivalTime().empty() ? "Not set" : f.getArrivalTime()) +
        "\n" +

        "Price: $" +
        QString::number(
            f.getPrice(),
            'f',
            2
        )
    );


    bookButton->setEnabled(
        true
    );


    paymentButton->setEnabled(
        false
    );
}


// -----------------------------------------------------------------------------
// CREATE RESERVATION
// -----------------------------------------------------------------------------

void BookingView::createReservation()
{
    // Make sure a valid customer is logged in.
    if (customerID <= 0)
    {
        QMessageBox::warning(
            this,
            "Booking Failed",
            "No customer account is currently logged in."
        );

        return;
    }


    // Make sure a flight was selected.
    if (flightID <= 0)
    {
        QMessageBox::warning(
            this,
            "Booking Failed",
            "No flight is currently selected."
        );

        return;
    }


    // Customer ID is automatically taken from
    // the currently logged-in customer.
    reservationID =
        business.bookFlight(
            customerID,
            flightID
        );


    if (reservationID == -1)
    {
        QMessageBox::warning(
            this,
            "Booking Failed",
            "Could not book this flight. "
            "The flight may be full or unavailable."
        );

        return;
    }


    // Prevent the same booking from being created twice.
    bookButton->setEnabled(
        false
    );


    paymentButton->setEnabled(
        true
    );


    QMessageBox::information(
        this,
        "Booking Created",
        "Reservation " +
        QString::number(
            reservationID
        ) +
        " was created.\n\n"
        "Continue to payment to complete the booking."
    );
}