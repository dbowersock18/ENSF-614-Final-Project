#include "customer_view.h"
#include <QFormLayout>
#include <QVBoxLayout>
#include <QMessageBox>

CustomerView::CustomerView(Business &business) : business(business)
{
    // create a customer profile (agent only)
    profileBox = new QGroupBox("New Customer Profile");
    idBox = new QLineEdit;
    firstNameBox = new QLineEdit;
    lastNameBox = new QLineEdit;
    emailBox = new QLineEdit;
    phoneBox = new QLineEdit;
    QPushButton *createButton = new QPushButton("Create Customer");
    QFormLayout *profileForm = new QFormLayout(profileBox);
    profileForm->addRow("Customer ID:", idBox);
    profileForm->addRow("First name:", firstNameBox);
    profileForm->addRow("Last name:", lastNameBox);
    profileForm->addRow("Email:", emailBox);
    profileForm->addRow("Phone:", phoneBox);
    profileForm->addRow(createButton);

    // cancel a reservation
    QGroupBox *reservationGroup = new QGroupBox("Cancel a Reservation");
    reservationBox = new QLineEdit;
    QPushButton *cancelButton = new QPushButton("Cancel Reservation");
    QFormLayout *reservationForm = new QFormLayout(reservationGroup);
    reservationForm->addRow("Reservation ID:", reservationBox);
    reservationForm->addRow(cancelButton);

    backButton = new QPushButton("Back");

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(profileBox);
    layout->addWidget(reservationGroup);
    layout->addStretch();
    layout->addWidget(backButton);

    connect(createButton, &QPushButton::clicked, this, &CustomerView::createCustomer);
    connect(cancelButton, &QPushButton::clicked, this, &CustomerView::cancelReservation);
}

void CustomerView::showFor(QString role)
{
    profileBox->setVisible(role == "Agent");
    reservationBox->clear();
}

void CustomerView::createCustomer()
{
    bool ok;
    int id = idBox->text().toInt(&ok);
    if (!ok)
    {
        QMessageBox::warning(this, "Invalid ID", "Please enter a customer ID number.");
        return;
    }

    bool added = business.addCustomer(id, firstNameBox->text().toStdString(), lastNameBox->text().toStdString(),
                                      emailBox->text().toStdString(), phoneBox->text().toStdString());
    if (!added)
    {
        QMessageBox::warning(this, "Not Added", "The customer could not be added. Check that the ID is new and the email is valid.");
        return;
    }

    QMessageBox::information(this, "Customer Added", "Customer " + QString::number(id) + " was created.");
    idBox->clear();
    firstNameBox->clear();
    lastNameBox->clear();
    emailBox->clear();
    phoneBox->clear();
}

void CustomerView::cancelReservation()
{
    bool ok;
    int id = reservationBox->text().toInt(&ok);
    if (!ok)
    {
        QMessageBox::warning(this, "Invalid ID", "Please enter a reservation ID number.");
        return;
    }

    if (!business.cancelReservation(id))
    {
        QMessageBox::warning(this, "Not Cancelled", "This reservation does not exist or is already cancelled.");
        return;
    }
    QMessageBox::information(this, "Reservation Cancelled", "Reservation " + QString::number(id) + " was cancelled and any payment was refunded.");
    reservationBox->clear();
}