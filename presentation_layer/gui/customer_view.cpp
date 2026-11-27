#include "customer_view.h"

#include <QFormLayout>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QHeaderView>
#include <QAbstractItemView>

#include <string>
#include <vector>

using namespace std;


// -----------------------------------------------------------------------------
// CONSTRUCTOR
// -----------------------------------------------------------------------------

CustomerView::CustomerView(Business &business)
    : business(business),
      displayedCustomerID(-1)
{
    // -------------------------------------------------------------------------
    // MY RESERVATIONS TABLE
    // -------------------------------------------------------------------------

    reservationTableBox =
        new QGroupBox("My Reservations");


    reservationTable =
        new QTableWidget(0, 8);


    reservationTable->setHorizontalHeaderLabels(
        {
            "Reservation ID",
            "Flight ID",
            "Airline",
            "Origin",
            "Destination",
            "Flight Date",
            "Booking Date",
            "Status"
        }
    );


    reservationTable->setSelectionBehavior(
        QAbstractItemView::SelectRows
    );


    reservationTable->setSelectionMode(
        QAbstractItemView::SingleSelection
    );


    reservationTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers
    );


    reservationTable
        ->horizontalHeader()
        ->setSectionResizeMode(
            QHeaderView::Stretch
        );


    QPushButton *refreshReservationsButton =
        new QPushButton("Refresh Reservations");


    QVBoxLayout *reservationTableLayout =
        new QVBoxLayout(reservationTableBox);


    reservationTableLayout->addWidget(
        reservationTable
    );


    reservationTableLayout->addWidget(
        refreshReservationsButton
    );


    // -------------------------------------------------------------------------
    // CREATE CUSTOMER PROFILE
    // Agent only
    // -------------------------------------------------------------------------

    profileBox =
        new QGroupBox("New Customer Profile");


    idBox =
        new QLineEdit;

    firstNameBox =
        new QLineEdit;

    lastNameBox =
        new QLineEdit;

    emailBox =
        new QLineEdit;

    phoneBox =
        new QLineEdit;


    idBox->setPlaceholderText(
        "e.g. 1001"
    );

    firstNameBox->setPlaceholderText(
        "First name"
    );

    lastNameBox->setPlaceholderText(
        "Last name"
    );

    emailBox->setPlaceholderText(
        "customer@example.com"
    );

    phoneBox->setPlaceholderText(
        "403-555-0101"
    );


    QPushButton *createButton =
        new QPushButton("Create Customer");


    QFormLayout *profileForm =
        new QFormLayout(profileBox);


    profileForm->addRow(
        "Customer ID:",
        idBox
    );

    profileForm->addRow(
        "First name:",
        firstNameBox
    );

    profileForm->addRow(
        "Last name:",
        lastNameBox
    );

    profileForm->addRow(
        "Email:",
        emailBox
    );

    profileForm->addRow(
        "Phone:",
        phoneBox
    );

    profileForm->addRow(
        createButton
    );


    // -------------------------------------------------------------------------
    // EDIT CUSTOMER PROFILE
    // Agent only
    // -------------------------------------------------------------------------

    editProfileBox =
        new QGroupBox("Edit Customer Profile");


    editIdBox =
        new QLineEdit;

    editFirstNameBox =
        new QLineEdit;

    editLastNameBox =
        new QLineEdit;

    editEmailBox =
        new QLineEdit;

    editPhoneBox =
        new QLineEdit;


    editIdBox->setPlaceholderText(
        "Existing customer ID"
    );

    editFirstNameBox->setPlaceholderText(
        "New first name"
    );

    editLastNameBox->setPlaceholderText(
        "New last name"
    );

    editEmailBox->setPlaceholderText(
        "New email"
    );

    editPhoneBox->setPlaceholderText(
        "New phone"
    );


    QPushButton *updateButton =
        new QPushButton("Update Customer");


    QFormLayout *editForm =
        new QFormLayout(editProfileBox);


    editForm->addRow(
        "Customer ID:",
        editIdBox
    );

    editForm->addRow(
        "First name:",
        editFirstNameBox
    );

    editForm->addRow(
        "Last name:",
        editLastNameBox
    );

    editForm->addRow(
        "Email:",
        editEmailBox
    );

    editForm->addRow(
        "Phone:",
        editPhoneBox
    );

    editForm->addRow(
        updateButton
    );


    // -------------------------------------------------------------------------
    // CANCEL RESERVATION
    // -------------------------------------------------------------------------

    reservationCancelBox =
        new QGroupBox("Cancel a Reservation");


    reservationBox =
        new QLineEdit;


    reservationBox->setPlaceholderText(
        "Reservation ID"
    );


    QPushButton *cancelButton =
        new QPushButton("Cancel Reservation");


    QFormLayout *reservationForm =
        new QFormLayout(reservationCancelBox);


    reservationForm->addRow(
        "Reservation ID:",
        reservationBox
    );

    reservationForm->addRow(
        cancelButton
    );


    // -------------------------------------------------------------------------
    // BACK BUTTON
    // -------------------------------------------------------------------------

    backButton =
        new QPushButton("Back");


    // -------------------------------------------------------------------------
    // MAIN LAYOUT
    // -------------------------------------------------------------------------

    QVBoxLayout *layout =
        new QVBoxLayout(this);


    layout->addWidget(
        reservationTableBox
    );


    layout->addWidget(
        profileBox
    );


    layout->addWidget(
        editProfileBox
    );


    layout->addWidget(
        reservationCancelBox
    );


    layout->addStretch();


    layout->addWidget(
        backButton
    );


    // -------------------------------------------------------------------------
    // BUTTON CONNECTIONS
    // -------------------------------------------------------------------------

    connect(
        refreshReservationsButton,
        &QPushButton::clicked,
        this,
        &CustomerView::refreshReservations
    );


    connect(
        createButton,
        &QPushButton::clicked,
        this,
        &CustomerView::createCustomer
    );


    connect(
        updateButton,
        &QPushButton::clicked,
        this,
        &CustomerView::updateCustomer
    );


    connect(
        cancelButton,
        &QPushButton::clicked,
        this,
        &CustomerView::cancelReservation
    );
}


// -----------------------------------------------------------------------------
// SHOW VIEW FOR ROLE
// -----------------------------------------------------------------------------

void CustomerView::showFor(
    const QString& role,
    int currentCustomerID)
{
    displayedCustomerID =
        currentCustomerID;


    bool isCustomer =
        (role == "Customer");


    bool isAgent =
        (role == "Agent");


    // Customer-only reservation table
    reservationTableBox->setVisible(
        isCustomer
    );


    // Customer profile management belongs to the Agent
    profileBox->setVisible(
        isAgent
    );


    editProfileBox->setVisible(
        isAgent
    );


    // Both customers and agents may cancel reservations
    reservationCancelBox->setVisible(
        isCustomer || isAgent
    );


    reservationBox->clear();


    if (isCustomer)
    {
        refreshReservations();
    }
    else
    {
        reservationTable->clearContents();

        reservationTable->setRowCount(0);
    }
}


// -----------------------------------------------------------------------------
// REFRESH CUSTOMER RESERVATIONS
// -----------------------------------------------------------------------------

void CustomerView::refreshReservations()
{
    reservationTable->clearContents();

    reservationTable->setRowCount(0);


    if (displayedCustomerID <= 0)
    {
        return;
    }


    vector<ReservationRecord> reservations =
        business.getCustomerReservations(
            displayedCustomerID
        );


    reservationTable->setRowCount(
        static_cast<int>(
            reservations.size()
        )
    );


    for (
        int i = 0;
        i < static_cast<int>(reservations.size());
        i++
    )
    {
        const ReservationRecord& reservation =
            reservations[i];


        // Reservation ID
        reservationTable->setItem(
            i,
            0,
            new QTableWidgetItem(
                QString::number(
                    reservation.reservationID
                )
            )
        );


        // Flight ID
        reservationTable->setItem(
            i,
            1,
            new QTableWidgetItem(
                QString::number(
                    reservation.flightID
                )
            )
        );


        // Airline
        reservationTable->setItem(
            i,
            2,
            new QTableWidgetItem(
                QString::fromStdString(
                    reservation.airline
                )
            )
        );


        // Origin
        reservationTable->setItem(
            i,
            3,
            new QTableWidgetItem(
                QString::fromStdString(
                    reservation.origin
                )
            )
        );


        // Destination
        reservationTable->setItem(
            i,
            4,
            new QTableWidgetItem(
                QString::fromStdString(
                    reservation.destination
                )
            )
        );


        // Flight date
        reservationTable->setItem(
            i,
            5,
            new QTableWidgetItem(
                QString::fromStdString(
                    reservation.flightDate
                )
            )
        );


        // Booking date
        reservationTable->setItem(
            i,
            6,
            new QTableWidgetItem(
                QString::fromStdString(
                    reservation.bookingDate
                )
            )
        );


        // Reservation status
        reservationTable->setItem(
            i,
            7,
            new QTableWidgetItem(
                QString::fromStdString(
                    reservation.status
                )
            )
        );
    }
}


// -----------------------------------------------------------------------------
// CREATE CUSTOMER
// -----------------------------------------------------------------------------

void CustomerView::createCustomer()
{
    bool ok;


    int id =
        idBox->text()
             .trimmed()
             .toInt(&ok);


    if (!ok)
    {
        QMessageBox::warning(
            this,
            "Invalid ID",
            "Please enter a customer ID number."
        );

        return;
    }


    bool added =
        business.addCustomer(
            id,
            firstNameBox->text()
                        .trimmed()
                        .toStdString(),

            lastNameBox->text()
                       .trimmed()
                       .toStdString(),

            emailBox->text()
                    .trimmed()
                    .toStdString(),

            phoneBox->text()
                    .trimmed()
                    .toStdString()
        );


    if (!added)
    {
        QMessageBox::warning(
            this,
            "Not Added",
            "The customer could not be added. "
            "Check that the ID is new and the email is valid."
        );

        return;
    }


    QMessageBox::information(
        this,
        "Customer Added",
        "Customer " +
        QString::number(id) +
        " was created."
    );


    idBox->clear();
    firstNameBox->clear();
    lastNameBox->clear();
    emailBox->clear();
    phoneBox->clear();
}


// -----------------------------------------------------------------------------
// UPDATE CUSTOMER
// -----------------------------------------------------------------------------

void CustomerView::updateCustomer()
{
    bool ok;


    int customerID =
        editIdBox->text()
                 .trimmed()
                 .toInt(&ok);


    if (!ok)
    {
        QMessageBox::warning(
            this,
            "Invalid ID",
            "Please enter an existing customer ID."
        );

        return;
    }


    string firstName =
        editFirstNameBox->text()
                        .trimmed()
                        .toStdString();


    string lastName =
        editLastNameBox->text()
                       .trimmed()
                       .toStdString();


    string email =
        editEmailBox->text()
                    .trimmed()
                    .toStdString();


    string phone =
        editPhoneBox->text()
                    .trimmed()
                    .toStdString();


    bool updated =
        business.updateCustomer(
            customerID,
            firstName,
            lastName,
            email,
            phone
        );


    if (!updated)
    {
        QMessageBox::warning(
            this,
            "Not Updated",
            "The customer could not be updated. "
            "Check the customer ID, name, and email."
        );

        return;
    }


    QMessageBox::information(
        this,
        "Customer Updated",
        "Customer " +
        QString::number(customerID) +
        " was updated."
    );


    editIdBox->clear();
    editFirstNameBox->clear();
    editLastNameBox->clear();
    editEmailBox->clear();
    editPhoneBox->clear();
}


// -----------------------------------------------------------------------------
// CANCEL RESERVATION
// -----------------------------------------------------------------------------

void CustomerView::cancelReservation()
{
    bool ok;


    int reservationID =
        reservationBox->text()
                      .trimmed()
                      .toInt(&ok);


    if (!ok || reservationID <= 0)
    {
        QMessageBox::warning(
            this,
            "Invalid ID",
            "Please enter a valid reservation ID."
        );

        return;
    }


    // A customer should only be able to cancel one
    // of the customer's own reservations.
    if (displayedCustomerID > 0)
    {
        vector<ReservationRecord> reservations =
            business.getCustomerReservations(
                displayedCustomerID
            );


        bool belongsToCurrentCustomer =
            false;


        for (
            const ReservationRecord& reservation :
            reservations
        )
        {
            if (
                reservation.reservationID ==
                reservationID
            )
            {
                belongsToCurrentCustomer =
                    true;

                break;
            }
        }


        if (!belongsToCurrentCustomer)
        {
            QMessageBox::warning(
                this,
                "Not Cancelled",
                "This reservation does not belong to the current customer."
            );

            return;
        }
    }


    if (
        !business.cancelReservation(
            reservationID
        )
    )
    {
        QMessageBox::warning(
            this,
            "Not Cancelled",
            "This reservation does not exist or is already cancelled."
        );

        return;
    }


    QMessageBox::information(
        this,
        "Reservation Cancelled",
        "Reservation " +
        QString::number(reservationID) +
        " was cancelled and any payment was refunded."
    );


    reservationBox->clear();


    // Update CONFIRMED to CANCELLED immediately
    refreshReservations();
}