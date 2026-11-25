#ifndef CUSTOMER_VIEW_H
#define CUSTOMER_VIEW_H

#include <QWidget>
#include <QLineEdit>
#include <QGroupBox>
#include <QPushButton>
#include "business_logic_layer.h"

class CustomerView : public QWidget
{
public:
    CustomerView(Business &business);
    void showFor(QString role);

    QPushButton *backButton;

private:
    Business &business;
    QGroupBox *profileBox;
    QLineEdit *idBox;
    QLineEdit *firstNameBox;
    QLineEdit *lastNameBox;
    QLineEdit *emailBox;
    QLineEdit *phoneBox;
    QLineEdit *reservationBox;

    void createCustomer();
    void cancelReservation();
};

#endif