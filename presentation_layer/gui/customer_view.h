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


    // ---------------- CREATE CUSTOMER ----------------

    QGroupBox *profileBox;

    QLineEdit *idBox;
    QLineEdit *firstNameBox;
    QLineEdit *lastNameBox;
    QLineEdit *emailBox;
    QLineEdit *phoneBox;


    // ---------------- EDIT CUSTOMER ----------------

    QGroupBox *editProfileBox;

    QLineEdit *editIdBox;
    QLineEdit *editFirstNameBox;
    QLineEdit *editLastNameBox;
    QLineEdit *editEmailBox;
    QLineEdit *editPhoneBox;


    // ---------------- RESERVATION ----------------

    QLineEdit *reservationBox;


    // ---------------- METHODS ----------------

    void createCustomer();

    void updateCustomer();

    void cancelReservation();
};


#endif