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


    // -------------------------------------------------------------------------
    // PAYMENT METHOD
    // -------------------------------------------------------------------------

    methodBox =
        new QComboBox;


    methodBox->addItem(
        "CREDIT"
    );


    methodBox->addItem(
        "DEBIT"
    );


    // -------------------------------------------------------------------------
    // CARD NUMBER
    // -------------------------------------------------------------------------

    cardBox =
        new QLineEdit;


    cardBox->setPlaceholderText(
        "Test card only - do not enter a real card"
    );


    // -------------------------------------------------------------------------
    // PROMOTION CODE
    // -------------------------------------------------------------------------

    promoCodeBox =
        new QLineEdit;


    promoCodeBox->setPlaceholderText(
        "Optional - e.g. SAVE10"
    );


    // -------------------------------------------------------------------------
    // BUTTONS
    // -------------------------------------------------------------------------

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


    form->addRow(
        "Promotion code:",
        promoCodeBox
    );


    // -------------------------------------------------------------------------
    // TEST PAYMENT INFORMATION
    // -------------------------------------------------------------------------

    QLabel *testCardHint =
        new QLabel(
            "Test payment only. "
            "Do not enter a real card number.\n"
            "Test card: 4111 1111 1111 1111\n\n"
            "If you received a monthly promotion, "
            "enter its promotion code above."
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
        "\nAmount before discounts: $" +
        QString::number(
            amount,
            'f',
            2
        )
    );


    // Clear information from a previous payment
    cardBox->clear();

    promoCodeBox->clear();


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


    string promoCode =
        promoCodeBox
            ->text()
            .trimmed()
            .toStdString();


    // The business layer already handles:
    //
    // - promotion existence
    // - converting code to uppercase
    // - active / inactive status
    // - expiry
    // - remaining uses
    // - percentage discounts
    // - fixed discounts
    // - final payment amount
    //
    int paymentID =
        business.payForReservation(
            reservationID,
            method,
            card,
            promoCode
        );


    if (paymentID == -1)
    {
        QMessageBox::warning(
            this,
            "Payment Declined",
            "The payment could not be processed.\n\n"
            "Check the card number and promotion code. "
            "The promotion may also be invalid, expired, "
            "inactive, or fully used."
        );


        return;
    }


    // Payment succeeded.
    // Retrieve the complete confirmation,
    // including any promotion discount.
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


    // Fallback in case detailed information
    // cannot be retrieved.
    if (!found)
    {
        QMessageBox::information(
            this,
            "Booking Confirmed",
            "Payment was approved and reservation " +
            QString::number(
                reservationID
            ) +
            " is confirmed."
        );


        return;
    }


    QString message;


    // -------------------------------------------------------------------------
    // RESERVATION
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
    // CUSTOMER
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
    // FLIGHT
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


    message += "Departure: " + QString::fromStdString(
        confirmation.departureTime.empty() ? "Not set" : confirmation.departureTime) + "\n";
    message += "Arrival: " + QString::fromStdString(
        confirmation.arrivalTime.empty() ? "Not set" : confirmation.arrivalTime) + "\n";

    message +=
        "Original Price: $" +
        QString::number(
            confirmation.flightPrice,
            'f',
            2
        ) +
        "\n\n";


    // -------------------------------------------------------------------------
    // PROMOTION
    // -------------------------------------------------------------------------

    if (!confirmation.promoCode.empty())
    {
        message +=
            "Promotion Code: " +
            QString::fromStdString(
                confirmation.promoCode
            ) +
            "\n";


        message +=
            "Discount: -$" +
            QString::number(
                confirmation.discount,
                'f',
                2
            ) +
            "\n\n";
    }


    // -------------------------------------------------------------------------
    // PAYMENT
    // -------------------------------------------------------------------------

    if (confirmation.hasPayment)
    {
        message +=
            "Amount Paid: $" +
            QString::number(
                confirmation.amountPaid,
                'f',
                2
            ) +
            "\n";


        message +=
            "Payment ID: " +
            QString::number(
                confirmation.paymentID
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
    // DISPLAY CONFIRMATION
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
        QString::number(
            reservationID
        ) +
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