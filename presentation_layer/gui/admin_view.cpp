#include "admin_view.h"

#include <QFormLayout>
#include <QVBoxLayout>
#include <QGroupBox>
#include <QMessageBox>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QScrollArea>

#include <vector>
#include <string>

using namespace std;


// -----------------------------------------------------------------------------
// CONSTRUCTOR
// -----------------------------------------------------------------------------

AdminView::AdminView(Business &business)
    : business(business)
{
    // -------------------------------------------------------------------------
    // FLIGHT TABLE
    // -------------------------------------------------------------------------

    QGroupBox *flightTableBox =
        new QGroupBox("All Flights");


    flightTable =
        new QTableWidget(0, 10);


    flightTable->setHorizontalHeaderLabels(
        {
            "Flight ID",
            "Airline",
            "Origin",
            "Destination",
            "Date",
            "Price",
            "Total Seats",
            "Available Seats",
            "Departure",
            "Arrival"
        }
    );


    flightTable->setMinimumHeight(200);

    // Users can select a whole row
    flightTable->setSelectionBehavior(
        QAbstractItemView::SelectRows
    );


    // Only one flight can be selected at once
    flightTable->setSelectionMode(
        QAbstractItemView::SingleSelection
    );


    // Do not allow direct editing of database values
    flightTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers
    );


    // Stretch columns to fill the table
    flightTable
        ->horizontalHeader()
        ->setSectionResizeMode(
            QHeaderView::ResizeToContents
        );


    QPushButton *refreshButton =
        new QPushButton("Refresh Flights");


    QVBoxLayout *flightTableLayout =
        new QVBoxLayout(flightTableBox);


    flightTableLayout->addWidget(
        flightTable
    );


    flightTableLayout->addWidget(
        refreshButton
    );


    // -------------------------------------------------------------------------
    // ADD FLIGHT
    // -------------------------------------------------------------------------

    QGroupBox *addBox =
        new QGroupBox("Add a Flight");


    idBox =
        new QLineEdit;

    airlineBox =
        new QLineEdit;

    originBox =
        new QLineEdit;

    destinationBox =
        new QLineEdit;

    dateBox =
        new QLineEdit;

    departureTimeBox = new QLineEdit;
    arrivalTimeBox = new QLineEdit;
    departureTimeBox->setPlaceholderText("e.g. 09:30");
    arrivalTimeBox->setPlaceholderText("e.g. 12:00");

    priceBox =
        new QLineEdit;

    seatsBox =
        new QLineEdit;


    QPushButton *addButton =
        new QPushButton("Add Flight");


    QFormLayout *addForm =
        new QFormLayout(addBox);


    addForm->addRow(
        "Flight ID:",
        idBox
    );

    addForm->addRow(
        "Airline:",
        airlineBox
    );

    addForm->addRow(
        "Origin:",
        originBox
    );

    addForm->addRow(
        "Destination:",
        destinationBox
    );

    addForm->addRow(
        "Date (YYYY/MM/DD):",
        dateBox
    );

    addForm->addRow("Departure (HH:mm):", departureTimeBox);
    addForm->addRow("Arrival (HH:mm):", arrivalTimeBox);

    addForm->addRow(
        "Price:",
        priceBox
    );

    addForm->addRow(
        "Total seats:",
        seatsBox
    );

    addForm->addRow(
        addButton
    );


    // -------------------------------------------------------------------------
    // UPDATE FLIGHT
    // -------------------------------------------------------------------------

    QGroupBox *updateBox =
        new QGroupBox("Update a Flight");


    updateIdBox =
        new QLineEdit;

    updateAirlineBox =
        new QLineEdit;

    updateOriginBox =
        new QLineEdit;

    updateDestinationBox =
        new QLineEdit;

    updateDateBox =
        new QLineEdit;

    updateDepartureTimeBox = new QLineEdit;
    updateArrivalTimeBox = new QLineEdit;
    updateDepartureTimeBox->setPlaceholderText("e.g. 09:30");
    updateArrivalTimeBox->setPlaceholderText("e.g. 12:00");

    updatePriceBox =
        new QLineEdit;

    updateSeatsBox =
        new QLineEdit;


    QPushButton *updateButton =
        new QPushButton("Update Flight");


    QFormLayout *updateForm =
        new QFormLayout(updateBox);


    updateForm->addRow(
        "Flight ID:",
        updateIdBox
    );

    updateForm->addRow(
        "Airline:",
        updateAirlineBox
    );

    updateForm->addRow(
        "Origin:",
        updateOriginBox
    );

    updateForm->addRow(
        "Destination:",
        updateDestinationBox
    );

    updateForm->addRow(
        "Date (YYYY/MM/DD):",
        updateDateBox
    );

    updateForm->addRow("Departure (HH:mm):", updateDepartureTimeBox);
    updateForm->addRow("Arrival (HH:mm):", updateArrivalTimeBox);

    updateForm->addRow(
        "Price:",
        updatePriceBox
    );

    updateForm->addRow(
        "Total seats:",
        updateSeatsBox
    );

    updateForm->addRow(
        updateButton
    );


    // -------------------------------------------------------------------------
    // DELETE FLIGHT
    // -------------------------------------------------------------------------

    QGroupBox *deleteBox =
        new QGroupBox("Remove a Flight");


    deleteIdBox =
        new QLineEdit;


    QPushButton *removeButton =
        new QPushButton("Remove Flight");


    QFormLayout *deleteForm =
        new QFormLayout(deleteBox);


    deleteForm->addRow(
        "Flight ID:",
        deleteIdBox
    );

    deleteForm->addRow(
        removeButton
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


    // Flight table at the top
    layout->addWidget(
        flightTableBox
    );


    layout->addWidget(
        addBox
    );


    layout->addWidget(
        updateBox
    );


    layout->addWidget(
        deleteBox
    );


    layout->addStretch();


    // -------------------------------------------------------------------------
    // BUTTON CONNECTIONS
    // -------------------------------------------------------------------------

    connect(
        refreshButton,
        &QPushButton::clicked,
        this,
        &AdminView::refreshFlights
    );


    connect(
        addButton,
        &QPushButton::clicked,
        this,
        &AdminView::addFlight
    );


    connect(
        updateButton,
        &QPushButton::clicked,
        this,
        &AdminView::updateFlight
    );


    connect(
        removeButton,
        &QPushButton::clicked,
        this,
        &AdminView::removeFlight
    );


    // -------------------------------------------------------------------------
    // LOAD FLIGHTS WHEN ADMIN VIEW IS CREATED
    // -------------------------------------------------------------------------

    refreshFlights();
}


// -----------------------------------------------------------------------------
// REFRESH FLIGHT TABLE
// -----------------------------------------------------------------------------

void AdminView::refreshFlights()
{
    // Empty search fields return every flight
    vector<Flight> flights =
        business.searchFlights(
            "",
            "",
            "",
            ""
        );


    // Clear the old table
    flightTable->clearContents();


    // Set correct number of rows
    flightTable->setRowCount(
        static_cast<int>(flights.size())
    );


    for (
        int i = 0;
        i < static_cast<int>(flights.size());
        i++
    )
    {
        const Flight& flight =
            flights[i];


        // Flight ID
        flightTable->setItem(
            i,
            0,
            new QTableWidgetItem(
                QString::number(
                    flight.getFlightID()
                )
            )
        );


        // Airline
        flightTable->setItem(
            i,
            1,
            new QTableWidgetItem(
                QString::fromStdString(
                    flight.getAirline()
                )
            )
        );


        // Origin
        flightTable->setItem(
            i,
            2,
            new QTableWidgetItem(
                QString::fromStdString(
                    flight.getOrigin()
                )
            )
        );


        // Destination
        flightTable->setItem(
            i,
            3,
            new QTableWidgetItem(
                QString::fromStdString(
                    flight.getDestination()
                )
            )
        );


        // Date
        flightTable->setItem(
            i,
            4,
            new QTableWidgetItem(
                QString::fromStdString(
                    flight.getDate()
                )
            )
        );


        // Price
        flightTable->setItem(
            i,
            5,
            new QTableWidgetItem(
                "$" +
                QString::number(
                    flight.getPrice(),
                    'f',
                    2
                )
            )
        );


        // Total seats
        flightTable->setItem(
            i,
            6,
            new QTableWidgetItem(
                QString::number(
                    flight.getTotalSeats()
                )
            )
        );


        // Available seats
        flightTable->setItem(
            i,
            7,
            new QTableWidgetItem(
                QString::number(
                    flight.getAvailableSeats()
                )
            )
        );

        flightTable->setItem(i, 8, new QTableWidgetItem(
            QString::fromStdString(flight.getDepartureTime().empty() ? "Not set" : flight.getDepartureTime())));
        flightTable->setItem(i, 9, new QTableWidgetItem(
            QString::fromStdString(flight.getArrivalTime().empty() ? "Not set" : flight.getArrivalTime())));
    }
}


// -----------------------------------------------------------------------------
// ADD FLIGHT
// -----------------------------------------------------------------------------

void AdminView::addFlight()
{
    bool idOk;
    bool priceOk;
    bool seatsOk;


    int id =
        idBox->text()
             .trimmed()
             .toInt(&idOk);


    double price =
        priceBox->text()
                .trimmed()
                .toDouble(&priceOk);


    int seats =
        seatsBox->text()
                .trimmed()
                .toInt(&seatsOk);


    string airline =
        airlineBox->text()
                  .trimmed()
                  .toStdString();


    string origin =
        originBox->text()
                 .trimmed()
                 .toStdString();


    string destination =
        destinationBox->text()
                      .trimmed()
                      .toStdString();


    string date =
        dateBox->text()
               .trimmed()
               .toStdString();


    if (
        !idOk ||
        !priceOk ||
        !seatsOk ||
        airline.empty() ||
        origin.empty() ||
        destination.empty() ||
        date.empty()
    )
    {
        QMessageBox::warning(
            this,
            "Missing Information",
            "Please fill in every field. "
            "ID, price and seats must be numbers."
        );

        return;
    }


    if (
        id <= 0 ||
        price <= 0 ||
        seats <= 0
    )
    {
        QMessageBox::warning(
            this,
            "Invalid Flight",
            "Flight ID, price and total seats must be greater than zero."
        );

        return;
    }


    if (origin == destination)
    {
        QMessageBox::warning(
            this,
            "Invalid Route",
            "Origin and destination cannot be the same."
        );

        return;
    }


    bool added = business.addFlight(
        id,
        airline,
        origin,
        destination,
        date,
        price,
        seats,
        departureTimeBox->text().trimmed().toStdString(),
        arrivalTimeBox->text().trimmed().toStdString()
    );

    if (!added)
    {
        QMessageBox::warning(this, "Flight Not Added",
            "Check that the ID is unused and both times use HH:mm (00:00 to 23:59).");
        return;
    }


    QMessageBox::information(
        this,
        "Flight Added",
        "Flight " +
        QString::number(id) +
        " was added."
    );


    // Clear fields
    idBox->clear();
    airlineBox->clear();
    originBox->clear();
    destinationBox->clear();
    dateBox->clear();
    departureTimeBox->clear();
    arrivalTimeBox->clear();
    priceBox->clear();
    seatsBox->clear();


    // Refresh table so the new flight appears immediately
    refreshFlights();
}


// -----------------------------------------------------------------------------
// UPDATE FLIGHT
// -----------------------------------------------------------------------------

void AdminView::updateFlight()
{
    bool idOk;
    bool priceOk;
    bool seatsOk;


    int id =
        updateIdBox->text()
                   .trimmed()
                   .toInt(&idOk);


    double price =
        updatePriceBox->text()
                      .trimmed()
                      .toDouble(&priceOk);


    int seats =
        updateSeatsBox->text()
                      .trimmed()
                      .toInt(&seatsOk);


    string airline =
        updateAirlineBox->text()
                        .trimmed()
                        .toStdString();


    string origin =
        updateOriginBox->text()
                       .trimmed()
                       .toStdString();


    string destination =
        updateDestinationBox->text()
                            .trimmed()
                            .toStdString();


    string date =
        updateDateBox->text()
                     .trimmed()
                     .toStdString();


    if (
        !idOk ||
        !priceOk ||
        !seatsOk ||
        airline.empty() ||
        origin.empty() ||
        destination.empty() ||
        date.empty()
    )
    {
        QMessageBox::warning(
            this,
            "Missing Information",
            "Please fill in every field. "
            "ID, price and seats must be numbers."
        );

        return;
    }


    bool updated =
        business.updateFlight(
            id,
            airline,
            origin,
            destination,
            date,
            price,
            seats,
            updateDepartureTimeBox->text().trimmed().toStdString(),
            updateArrivalTimeBox->text().trimmed().toStdString()
        );


    if (!updated)
    {
        QMessageBox::warning(
            this,
            "Flight Not Updated",
            "The flight could not be updated. "
            "Check the flight ID and flight information. "
            "Both times must use HH:mm (00:00 to 23:59). "
            "The total seat count also cannot be reduced "
            "below the number of seats already booked."
        );

        return;
    }


    QMessageBox::information(
        this,
        "Flight Updated",
        "Flight " +
        QString::number(id) +
        " was updated."
    );


    // Clear fields
    updateIdBox->clear();
    updateAirlineBox->clear();
    updateOriginBox->clear();
    updateDestinationBox->clear();
    updateDateBox->clear();
    updateDepartureTimeBox->clear();
    updateArrivalTimeBox->clear();
    updatePriceBox->clear();
    updateSeatsBox->clear();


    // Refresh table so changes are visible immediately
    refreshFlights();
}


// -----------------------------------------------------------------------------
// REMOVE FLIGHT
// -----------------------------------------------------------------------------

void AdminView::removeFlight()
{
    bool idOk;


    int id =
        deleteIdBox->text()
                   .trimmed()
                   .toInt(&idOk);


    if (!idOk || id <= 0)
    {
        QMessageBox::warning(
            this,
            "Invalid ID",
            "Please enter a valid flight ID."
        );

        return;
    }


    QString message =
        "Remove flight " +
        QString::number(id) +
        "?";


    if (
        QMessageBox::question(
            this,
            "Remove Flight",
            message
        ) != QMessageBox::Yes
    )
    {
        return;
    }


    bool removed =
        business.deleteFlight(id);


    if (!removed)
    {
        QMessageBox::warning(
            this,
            "Flight Not Removed",
            "The flight could not be removed. "
            "The flight may not exist or it may have reservation history."
        );

        return;
    }


    QMessageBox::information(
        this,
        "Flight Removed",
        "Flight " +
        QString::number(id) +
        " was removed."
    );


    deleteIdBox->clear();


    // Refresh table so deleted flight disappears immediately
    refreshFlights();
}