#ifndef CUSTOMER_VIEW_H
#define CUSTOMER_VIEW_H

#include <QWidget>
#include <QLineEdit>
#include <QGroupBox>
#include <QPushButton>
#include <QTableWidget>
#include <QLabel>

#include "business_logic_layer.h"


class CustomerView : public QWidget
{
public:
    CustomerView(Business &business);

    // Opens the view for the selected role.
    // currentCustomerID is used for the customer's reservation table.
    void showFor(
        const QString& role,
        int currentCustomerID
    );

    QPushButton *backButton;


private:
    Business &business;

    // ID of the customer whose reservations are currently displayed.
    // -1 means no customer is selected.
    int displayedCustomerID;
    bool agentMode = false;


    // ---------------- RESERVATION TABLE ----------------

    QGroupBox *reservationTableBox;
    QTableWidget *reservationTable;
    QGroupBox *customerLookupBox;
    QLineEdit *lookupCustomerIDBox;
    QLabel *reservationSummary;
    QPushButton *changeFlightButton;

    void refreshReservations();
    void loadCustomerReservations();
    void changeFlight();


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


    // ---------------- CANCEL RESERVATION ----------------

    QGroupBox *reservationCancelBox;
    QLineEdit *reservationBox;


    // ---------------- METHODS ----------------

    void createCustomer();

    void loadCustomer();

    void updateCustomer();

    void cancelReservation();
};


#endif
