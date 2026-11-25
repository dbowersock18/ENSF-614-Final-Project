#include "admin_view.h"
#include <QFormLayout>
#include <QVBoxLayout>
#include <QGroupBox>
#include <QMessageBox>

AdminView::AdminView(Business &business) : business(business)
{
    QGroupBox *addBox = new QGroupBox("Add a Flight");
    idBox = new QLineEdit;
    airlineBox = new QLineEdit;
    originBox = new QLineEdit;
    destinationBox = new QLineEdit;
    dateBox = new QLineEdit;
    priceBox = new QLineEdit;
    seatsBox = new QLineEdit;
    QPushButton *addButton = new QPushButton("Add Flight");
    QFormLayout *form = new QFormLayout(addBox);
    form->addRow("Flight ID:", idBox);
    form->addRow("Airline:", airlineBox);
    form->addRow("Origin:", originBox);
    form->addRow("Destination:", destinationBox);
    form->addRow("Date (YYYY/MM/DD):", dateBox);
    form->addRow("Price:", priceBox);
    form->addRow("Total seats:", seatsBox);
    form->addRow(addButton);

    QPushButton *removeButton = new QPushButton("Remove Last Added Flight");
    backButton = new QPushButton("Back");

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(addBox);
    layout->addWidget(removeButton);
    layout->addStretch();
    layout->addWidget(backButton);

    connect(addButton, &QPushButton::clicked, this, &AdminView::addFlight);
    connect(removeButton, &QPushButton::clicked, this, &AdminView::removeFlight);
}

void AdminView::addFlight()
{
    bool idOk, priceOk, seatsOk;
    int id = idBox->text().toInt(&idOk);
    double price = priceBox->text().toDouble(&priceOk);
    int seats = seatsBox->text().toInt(&seatsOk);

    if (!idOk || !priceOk || !seatsOk || airlineBox->text() == "" || originBox->text() == "" || destinationBox->text() == "" || dateBox->text() == "")
    {
        QMessageBox::warning(this, "Missing Information", "Please fill in every field. ID, price and seats must be numbers.");
        return;
    }

    business.addFlight(id, airlineBox->text().toStdString(), originBox->text().toStdString(),
                       destinationBox->text().toStdString(), dateBox->text().toStdString(), price, seats);
    QMessageBox::information(this, "Flight Added", "Flight " + QString::number(id) + " was added.");

    idBox->clear();
    airlineBox->clear();
    originBox->clear();
    destinationBox->clear();
    dateBox->clear();
    priceBox->clear();
    seatsBox->clear();
}

void AdminView::removeFlight()
{
    if (QMessageBox::question(this, "Remove Flight", "Remove the last added flight?") != QMessageBox::Yes)
        return;
    business.deleteLastEntry();
    QMessageBox::information(this, "Flight Removed", "The last added flight was removed.");
}