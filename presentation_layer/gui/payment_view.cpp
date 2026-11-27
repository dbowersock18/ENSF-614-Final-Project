#include "payment_view.h"

#include <QFormLayout>
#include <QVBoxLayout>
#include <QMessageBox>


// -----------------------------------------------------------------------------
// CONSTRUCTOR
// -----------------------------------------------------------------------------

PaymentView::PaymentView(Business &business)
    : business(business)
{
    reservationID = -1;


    amountLabel =
        new QLabel;


    methodBox =
        new QComboBox;


    methodBox->addItem(
        "CREDIT"
    );


    methodBox->addItem(
        "DEBIT"
    );


    cardBox =
        new QLineEdit;


    // Make it clear that this application only simulates payments
    cardBox->setPlaceholderText(
        "Test card only - do not enter a real card"
    );


    payButton =
        new QPushButton(
            "Pay"
        );


    cancelButton =
        new QPushButton(
            "Cancel Booking"
        );


    homeButton =
        new QPushButton(
            "Back to Home"
        );


    // -------------------------------------------------------------------------
    // PAYMENT FORM
    // -------------------------------------------------------------------------

    QFormLayout *form =
        new QFormLayout;


    form->addRow(
        "Payment method:",
        methodBox
    );


    form->addRow(
        "Card number:",
        cardBox
    );


    // -------------------------------------------------------------------------
    // TEST PAYMENT INFORMATION
    // -------------------------------------------------------------------------

    QLabel *testCardHint =
        new QLabel(
            "Test payment only. "
            "Do not enter a real card number.\n"
            "Test card: 4111 1111 1111 1111"
        );


    testCardHint->setWordWrap(
        true
    );


    // -------------------------------------------------------------------------
    // MAIN LAYOUT
    // -------------------------------------------------------------------------

    QVBoxLayout *layout =
        new QVBoxLayout(this);


    layout->addWidget(
        amountLabel
    );


    layout->addLayout(
        form
    );


    layout->addWidget(
        testCardHint
    );


    layout->addWidget(
        payButton
    );


    layout->addWidget(
        cancelButton
    );


    layout->addStretch();


    layout->addWidget(
        homeButton
    );


    // -------------------------------------------------------------------------
    // BUTTON CONNECTIONS
    // -------------------------------------------------------------------------

    connect(
        payButton,
        &QPushButton::clicked,
        this,
        &PaymentView::makePayment
    );


    connect(
        cancelButton,
        &QPushButton::clicked,
        this,
        &PaymentView::cancelBooking
    );
}


// -----------------------------------------------------------------------------
// SET RESERVATION
// -----------------------------------------------------------------------------

void PaymentView::setReservation(
    int id,
    double amount)
{
    reservationID =
        id;


    amountLabel->setText(
        "Reservation " +
        QString::number(id) +
        "\nAmount due: $" +
        QString::number(
            amount,
            'f',
            2
        )
    );


    cardBox->clear();


    payButton->setEnabled(
        true
    );


    cancelButton->setEnabled(
        true
    );


    homeButton->setEnabled(
        false
    );
}


// -----------------------------------------------------------------------------
// MAKE PAYMENT
// -----------------------------------------------------------------------------

void PaymentView::makePayment()
{
    string method =
        methodBox
            ->currentText()
            .toStdString();


    string card =
        cardBox
            ->text()
            .trimmed()
            .toStdString();


    int paymentID =
        business.payForReservation(
            reservationID,
            method,
            card
        );


    if (paymentID == -1)
    {
        QMessageBox::warning(
            this,
            "Payment Declined",
            "The payment was declined. "
            "Check the card number and try again, "
            "or cancel the booking."
        );

        return;
    }


    // Payment succeeded.
    // Retrieve and display the full booking confirmation.
    showBookingConfirmation();


    finish();
}


// -----------------------------------------------------------------------------
// SHOW BOOKING CONFIRMATION
// -----------------------------------------------------------------------------

void PaymentView::showBookingConfirmation()
{
    BookingConfirmationRecord confirmation;


    bool found =
        business.getBookingConfirmation(
            reservationID,
            confirmation
        );


    // Fallback message if the detailed confirmation
    // cannot be retrieved.
    if (!found)
    {
        QMessageBox::information(
            this,
            "Booking Confirmed",
            "Payment was approved and reservation " +
            QString::number(reservationID) +
            " is confirmed."
        );

        return;
    }


    QString message;


    // -------------------------------------------------------------------------
    // RESERVATION INFORMATION
    // -------------------------------------------------------------------------

    message +=
        "Reservation ID: " +
        QString::number(
            confirmation.reservationID
        ) +
        "\n";


    message +=
        "Status: " +
        QString::fromStdString(
            confirmation.reservationStatus
        ) +
        "\n\n";


    // -------------------------------------------------------------------------
    // CUSTOMER INFORMATION
    // -------------------------------------------------------------------------

    message +=
        "Customer: " +
        QString::fromStdString(
            confirmation.customerFirstName
        ) +
        " " +
        QString::fromStdString(
            confirmation.customerLastName
        ) +
        "\n";


    message +=
        "Email: " +
        QString::fromStdString(
            confirmation.customerEmail
        ) +
        "\n\n";


    // -------------------------------------------------------------------------
    // FLIGHT INFORMATION
    // -------------------------------------------------------------------------

    message +=
        "Flight ID: " +
        QString::number(
            confirmation.flightID
        ) +
        "\n";


    message +=
        "Airline: " +
        QString::fromStdString(
            confirmation.airline
        ) +
        "\n";


    message +=
        "Route: " +
        QString::fromStdString(
            confirmation.origin
        ) +
        " -> " +
        QString::fromStdString(
            confirmation.destination
        ) +
        "\n";


    message +=
        "Flight Date: " +
        QString::fromStdString(
            confirmation.flightDate
        ) +
        "\n";


    message +=
        "Flight Price: $" +
        QString::number(
            confirmation.flightPrice,
            'f',
            2
        ) +
        "\n\n";


    // -------------------------------------------------------------------------
    // PAYMENT INFORMATION
    // -------------------------------------------------------------------------

    if (confirmation.hasPayment)
    {
        message +=
            "Payment ID: " +
            QString::number(
                confirmation.paymentID
            ) +
            "\n";


        message +=
            "Amount Paid: $" +
            QString::number(
                confirmation.amountPaid,
                'f',
                2
            ) +
            "\n";


        message +=
            "Payment Method: " +
            QString::fromStdString(
                confirmation.paymentMethod
            ) +
            "\n";


        message +=
            "Card: **** " +
            QString::fromStdString(
                confirmation.cardLast4
            ) +
            "\n";


        message +=
            "Payment Status: " +
            QString::fromStdString(
                confirmation.paymentStatus
            ) +
            "\n";


        // Only show promotion information
        // when a promotion was actually used.
        if (!confirmation.promoCode.empty())
        {
            message +=
                "Promotion: " +
                QString::fromStdString(
                    confirmation.promoCode
                ) +
                "\n";


            message +=
                "Discount: $" +
                QString::number(
                    confirmation.discount,
                    'f',
                    2
                ) +
                "\n";
        }
    }
    else
    {
        message +=
            "Payment Status: UNPAID\n";
    }


    // -------------------------------------------------------------------------
    // BOOKING DATE
    // -------------------------------------------------------------------------

    message +=
        "\nBooking Date: " +
        QString::fromStdString(
            confirmation.bookingDate
        );


    // -------------------------------------------------------------------------
    // SHOW CONFIRMATION
    // -------------------------------------------------------------------------

    QMessageBox::information(
        this,
        "Booking Confirmation",
        message
    );
}


// -----------------------------------------------------------------------------
// CANCEL BOOKING
// -----------------------------------------------------------------------------

void PaymentView::cancelBooking()
{
    bool cancelled =
        business.cancelReservation(
            reservationID
        );


    if (!cancelled)
    {
        QMessageBox::warning(
            this,
            "Booking Not Cancelled",
            "The booking could not be cancelled."
        );

        return;
    }


    QMessageBox::information(
        this,
        "Booking Cancelled",
        "Reservation " +
        QString::number(reservationID) +
        " was cancelled and the seat was released."
    );


    finish();
}


// -----------------------------------------------------------------------------
// FINISH
// -----------------------------------------------------------------------------

void PaymentView::finish()
{
    payButton->setEnabled(
        false
    );


    cancelButton->setEnabled(
        false
    );


    homeButton->setEnabled(
        true
    );
}