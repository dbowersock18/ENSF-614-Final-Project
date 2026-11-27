#include "customer_view.h"

#include <QFormLayout>
#include <QVBoxLayout>
#include <QMessageBox>


// -----------------------------------------------------------------------------
// CONSTRUCTOR
// -----------------------------------------------------------------------------

CustomerView::CustomerView(Business &business)
    : business(business)
{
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


    idBox->setPlaceholderText("e.g. 1001");

    firstNameBox->setPlaceholderText("First name");

    lastNameBox->setPlaceholderText("Last name");

    emailBox->setPlaceholderText("customer@example.com");

    phoneBox->setPlaceholderText("403-555-0101");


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


    editIdBox->setPlaceholderText("Existing customer ID");

    editFirstNameBox->setPlaceholderText("New first name");

    editLastNameBox->setPlaceholderText("New last name");

    editEmailBox->setPlaceholderText("New email");

    editPhoneBox->setPlaceholderText("New phone");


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

    QGroupBox *reservationGroup =
        new QGroupBox("Cancel a Reservation");


    reservationBox =
        new QLineEdit;


    reservationBox->setPlaceholderText(
        "Reservation ID"
    );


    QPushButton *cancelButton =
        new QPushButton("Cancel Reservation");


    QFormLayout *reservationForm =
        new QFormLayout(reservationGroup);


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
        profileBox
    );

    layout->addWidget(
        editProfileBox
    );

    layout->addWidget(
        reservationGroup
    );

    layout->addStretch();

    layout->addWidget(
        backButton
    );


    // -------------------------------------------------------------------------
    // BUTTON CONNECTIONS
    // -------------------------------------------------------------------------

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

void CustomerView::showFor(QString role)
{
    // Customer profile management belongs to the Agent.
    profileBox->setVisible(
        role == "Agent"
    );

    editProfileBox->setVisible(
        role == "Agent"
    );


    // Clear reservation ID whenever the screen opens.
    reservationBox->clear();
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


    // Clear input fields after successful creation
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


    // Clear edit fields after successful update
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


    int id =
        reservationBox->text()
                      .trimmed()
                      .toInt(&ok);


    if (!ok)
    {
        QMessageBox::warning(
            this,
            "Invalid ID",
            "Please enter a reservation ID number."
        );

        return;
    }


    if (!business.cancelReservation(id))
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
        QString::number(id) +
        " was cancelled and any payment was refunded."
    );


    reservationBox->clear();
}