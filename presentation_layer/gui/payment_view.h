#ifndef PAYMENT_VIEW_H
#define PAYMENT_VIEW_H

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>

#include "business_logic_layer.h"


class PaymentView : public QWidget
{
public:
    PaymentView(Business &business);

    void setReservation(
        int id,
        double amount
    );

    QPushButton *homeButton;


private:
    Business &business;

    int reservationID;

    QLabel *amountLabel;

    QComboBox *methodBox;

    QLineEdit *cardBox;

    // Customer can enter the promotion code
    // received from the monthly promotion.
    QLineEdit *promoCodeBox;

    QPushButton *payButton;

    QPushButton *cancelButton;


    void makePayment();

    void cancelBooking();

    void finish();

    void showBookingConfirmation();
};


#endif