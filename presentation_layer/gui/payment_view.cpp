#include "payment_view.h"
#include <QFormLayout>
#include <QVBoxLayout>
#include <QMessageBox>

PaymentView::PaymentView(Business &business) : business(business)
{
    reservationID = -1;
    amountLabel = new QLabel;
    methodBox = new QComboBox;
    methodBox->addItem("CREDIT");
    methodBox->addItem("DEBIT");
    cardBox = new QLineEdit;
    payButton = new QPushButton("Pay");
    cancelButton = new QPushButton("Cancel Booking");
    homeButton = new QPushButton("Back to Home");

    QFormLayout *form = new QFormLayout;
    form->addRow("Payment method:", methodBox);
    form->addRow("Card number:", cardBox);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(amountLabel);
    layout->addLayout(form);
    layout->addWidget(payButton);
    layout->addWidget(cancelButton);
    layout->addStretch();
    layout->addWidget(homeButton);

    connect(payButton, &QPushButton::clicked, this, &PaymentView::makePayment);
    connect(cancelButton, &QPushButton::clicked, this, &PaymentView::cancelBooking);
}

void PaymentView::setReservation(int id, double amount)
{
    reservationID = id;
    amountLabel->setText("Reservation " + QString::number(id) + "\nAmount due: $" + QString::number(amount));
    cardBox->clear();
    payButton->setEnabled(true);
    cancelButton->setEnabled(true);
    homeButton->setEnabled(false);
}

void PaymentView::makePayment()
{
    string method = methodBox->currentText().toStdString();
    string card = cardBox->text().toStdString();

    int paymentID = business.payForReservation(reservationID, method, card);
    if (paymentID == -1)
    {
        QMessageBox::warning(this, "Payment Declined", "The payment was declined. Check the card number and try again, or cancel the booking.");
        return;
    }

    QMessageBox::information(this, "Booking Confirmed",
                             "Payment approved.\nReservation " + QString::number(reservationID) + " is confirmed.\nPayment number: " + QString::number(paymentID));
    finish();
}

void PaymentView::cancelBooking()
{
    business.cancelReservation(reservationID);
    QMessageBox::information(this, "Booking Cancelled", "The booking was cancelled and the seat was released.");
    finish();
}

void PaymentView::finish()
{
    payButton->setEnabled(false);
    cancelButton->setEnabled(false);
    homeButton->setEnabled(true);
}