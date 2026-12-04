#include "customer_view.h"
#include "flight_search_view.h"

#include <QFormLayout>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QDialog>
#include <QScrollArea>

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
    customerLookupBox = new QGroupBox("Find Customer Reservations");
    lookupCustomerIDBox = new QLineEdit;
    lookupCustomerIDBox->setPlaceholderText("Existing customer ID");
    QPushButton *loadButton = new QPushButton("Load Reservations");
    QFormLayout *lookupForm = new QFormLayout(customerLookupBox);
    lookupForm->addRow("Customer ID:", lookupCustomerIDBox);
    lookupForm->addRow(loadButton);
    // -------------------------------------------------------------------------
    // MY RESERVATIONS TABLE
    // -------------------------------------------------------------------------

    reservationTableBox =
        new QGroupBox("My Reservations");


    reservationTable =
        new QTableWidget(0, 10);
    reservationTable->setMinimumHeight(200);


    reservationTable->setHorizontalHeaderLabels(
        {
            "Reservation ID",
            "Flight ID",
            "Airline",
            "Origin",
            "Destination",
            "Flight Date",
            "Booking Date",
            "Status",
            "Departure",
            "Arrival"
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
            QHeaderView::ResizeToContents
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

    reservationSummary = new QLabel;
    reservationSummary->setWordWrap(true);
    changeFlightButton = new QPushButton("Change Flight");
    changeFlightButton->setEnabled(false);
    reservationTableLayout->addWidget(reservationSummary);
    reservationTableLayout->addWidget(changeFlightButton);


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


    QPushButton *loadCustomerButton = new QPushButton("Load Customer");

    QPushButton *updateButton =
        new QPushButton("Update Customer");


    QFormLayout *editForm =
        new QFormLayout(editProfileBox);


    editForm->addRow(
        "Customer ID:",
        editIdBox
    );

    editForm->addRow(loadCustomerButton);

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

    QVBoxLayout *outerLayout = new QVBoxLayout(this);
    QScrollArea *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    QWidget *content = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(content);
    scroll->setWidget(content);
    outerLayout->addWidget(scroll);
    outerLayout->addWidget(backButton);

    layout->addWidget(customerLookupBox);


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


    // -------------------------------------------------------------------------
    // BUTTON CONNECTIONS
    // -------------------------------------------------------------------------

    connect(loadButton, &QPushButton::clicked, this, &CustomerView::loadCustomerReservations);
    connect(lookupCustomerIDBox, &QLineEdit::returnPressed,
        this, &CustomerView::loadCustomerReservations);
    connect(lookupCustomerIDBox, &QLineEdit::textChanged, this, [this]()
    {
        if (!agentMode)
            return;
        displayedCustomerID = -1;
        reservationTable->setRowCount(0);
        reservationBox->clear();
        reservationSummary->setText("Load a customer to view reservations.");
        changeFlightButton->setEnabled(false);
    });
    connect(changeFlightButton, &QPushButton::clicked, this, &CustomerView::changeFlight);
    connect(reservationTable, &QTableWidget::itemSelectionChanged, this, [this]()
    {
        int row = reservationTable->currentRow();
        bool selected = row >= 0 && !reservationTable->selectedItems().isEmpty() &&
            reservationTable->item(row, 0) && reservationTable->item(row, 7);
        changeFlightButton->setEnabled(agentMode && selected &&
            reservationTable->item(row, 7)->text() == "CONFIRMED");
        if (selected)
            reservationBox->setText(reservationTable->item(row, 0)->text());
    });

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


    connect(loadCustomerButton, &QPushButton::clicked, this, &CustomerView::loadCustomer);
    connect(editIdBox, &QLineEdit::textChanged, this, [this]()
    {
        editFirstNameBox->clear();
        editLastNameBox->clear();
        editEmailBox->clear();
        editPhoneBox->clear();
    });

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
    agentMode = isAgent;
    customerLookupBox->setVisible(isAgent);
    lookupCustomerIDBox->clear();
    changeFlightButton->setVisible(isAgent);
    changeFlightButton->setEnabled(false);
    reservationTableBox->setTitle(isAgent ? "Customer Reservations" : "My Reservations");
    reservationSummary->setText(isAgent ? "Load a customer to view reservations." : "");


    // Agents look up a customer; customers see only their own history.
    reservationTableBox->setVisible(
        isCustomer || isAgent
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
    changeFlightButton->setEnabled(false);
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

    reservationSummary->setText(
        QString("Customer %1: %2 reservation(s).")
            .arg(displayedCustomerID).arg(static_cast<int>(reservations.size())));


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

        reservationTable->setItem(i, 8, new QTableWidgetItem(
            QString::fromStdString(reservation.departureTime.empty() ? "Not set" : reservation.departureTime)));
        reservationTable->setItem(i, 9, new QTableWidgetItem(
            QString::fromStdString(reservation.arrivalTime.empty() ? "Not set" : reservation.arrivalTime)));
    }
}


// -----------------------------------------------------------------------------
// CUSTOMER RESERVATION LOOKUP AND FLIGHT CHANGES
// -----------------------------------------------------------------------------

void CustomerView::loadCustomerReservations()
{
    if (!agentMode)
        return;
    bool ok = false;
    int customerID = lookupCustomerIDBox->text().trimmed().toInt(&ok);
    displayedCustomerID = -1;
    reservationTable->setRowCount(0);
    changeFlightButton->setEnabled(false);
    reservationBox->clear();
    if (!ok || !business.customerExists(customerID))
    {
        reservationSummary->setText("No customer loaded.");
        QMessageBox::warning(this, "Customer Not Found", "Enter an existing customer ID.");
        return;
    }
    displayedCustomerID = customerID;
    refreshReservations();
}

void CustomerView::changeFlight()
{
    if (!agentMode || displayedCustomerID <= 0)
        return;

    int row = reservationTable->currentRow();
    if (row < 0 || reservationTable->selectedItems().isEmpty() ||
        reservationTable->item(row, 7)->text() != "CONFIRMED")
        return;

    int reservationID = reservationTable->item(row, 0)->text().toInt();
    QDialog dialog(this);
    dialog.setWindowTitle("Change Flight");
    dialog.resize(850, 600);

    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->addWidget(new QLabel(
        "Select a replacement for reservation " + QString::number(reservationID)));
    FlightSearchView *search = new FlightSearchView(business);
    search->selectButton->setText("Change to Selected Flight");
    search->backButton->setText("Cancel Change");
    layout->addWidget(search);

    connect(search->backButton, &QPushButton::clicked, &dialog, &QDialog::reject);
    connect(search->selectButton, &QPushButton::clicked, &dialog,
        [this, search, &dialog, reservationID]()
    {
        Flight *flight = search->selectedFlight();
        if (!flight)
            return;

        QString message = QString("Change reservation %1 to flight %2?\n"
            "%3 to %4 on %5\nDeparture: %7  Arrival: %8\nFare: $%6\n\n"
            "Completed payments will remain unchanged.")
            .arg(reservationID).arg(flight->getFlightID())
            .arg(QString::fromStdString(flight->getOrigin()))
            .arg(QString::fromStdString(flight->getDestination()))
            .arg(QString::fromStdString(flight->getDate()))
            .arg(flight->getPrice(), 0, 'f', 2)
            .arg(QString::fromStdString(flight->getDepartureTime().empty() ? "Not set" : flight->getDepartureTime()))
            .arg(QString::fromStdString(flight->getArrivalTime().empty() ? "Not set" : flight->getArrivalTime()));

        if (QMessageBox::question(&dialog, "Confirm Flight Change", message,
                QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
            return;

        string error;
        if (!business.modifyReservation(displayedCustomerID, reservationID,
                flight->getFlightID(), error))
        {
            QMessageBox::warning(&dialog, "Flight Not Changed", QString::fromStdString(error));
            return;
        }
        dialog.accept();
    });

    if (dialog.exec() == QDialog::Accepted)
    {
        refreshReservations();
        QString message = "Reservation " + QString::number(reservationID) + " was updated.";
        QMessageBox::information(this, "Flight Changed", message);
    }
}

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

void CustomerView::loadCustomer()
{
    if (!agentMode)
        return;

    bool ok;
    int customerID = editIdBox->text().trimmed().toInt(&ok);
    string firstName, lastName, email, phone;

    if (!ok || !business.getCustomer(customerID, firstName, lastName, email, phone))
    {
        editFirstNameBox->clear();
        editLastNameBox->clear();
        editEmailBox->clear();
        editPhoneBox->clear();
        QMessageBox::warning(this, "Customer Not Found", "Enter an existing customer ID.");
        return;
    }

    editFirstNameBox->setText(QString::fromStdString(firstName));
    editLastNameBox->setText(QString::fromStdString(lastName));
    editEmailBox->setText(QString::fromStdString(email));
    editPhoneBox->setText(QString::fromStdString(phone));
}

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
