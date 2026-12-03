#include "flight_search_view.h"

#include <QVBoxLayout>
#include <QFormLayout>
#include <QMessageBox>
#include <QHeaderView>
#include <QAbstractItemView>

#include <string>
#include <vector>

using namespace std;


// -----------------------------------------------------------------------------
// CONSTRUCTOR
// -----------------------------------------------------------------------------

FlightSearchView::FlightSearchView(Business &business)
    : business(business)
{
    // -------------------------------------------------------------------------
    // SEARCH INPUTS
    // -------------------------------------------------------------------------

    originBox = new QLineEdit;

    destinationBox = new QLineEdit;

    dateBox = new QLineEdit;

    airlineBox = new QLineEdit;


    // Helpful placeholder text
    originBox->setPlaceholderText("e.g. Calgary");

    destinationBox->setPlaceholderText("e.g. Vancouver");

    dateBox->setPlaceholderText("e.g. 2026/12/01");

    airlineBox->setPlaceholderText("e.g. WestJet");


    // -------------------------------------------------------------------------
    // SEARCH FORM
    // -------------------------------------------------------------------------

    QFormLayout *form = new QFormLayout;

    form->addRow(
        "Origin:",
        originBox
    );

    form->addRow(
        "Destination:",
        destinationBox
    );

    form->addRow(
        "Date (YYYY/MM/DD):",
        dateBox
    );

    form->addRow(
        "Airline (optional):",
        airlineBox
    );


    // -------------------------------------------------------------------------
    // BUTTONS
    // -------------------------------------------------------------------------

    QPushButton *searchButton =
        new QPushButton("Search");

    selectButton =
        new QPushButton("Book Selected Flight");

    backButton =
        new QPushButton("Back");


    // -------------------------------------------------------------------------
    // RESULTS TABLE
    // -------------------------------------------------------------------------

    resultsTable =
        new QTableWidget(0, 8);


    resultsTable->setHorizontalHeaderLabels(
        {
            "Airline",
            "From",
            "To",
            "Date",
            "Price",
            "Seats Left",
            "Departure",
            "Arrival"
        }
    );


    // Select entire rows
    resultsTable->setSelectionBehavior(
        QAbstractItemView::SelectRows
    );


    // Only allow one flight to be selected
    resultsTable->setSelectionMode(
        QAbstractItemView::SingleSelection
    );


    // The user should not edit database information
    // directly inside the table.
    resultsTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers
    );


    // Stretch columns across the available table width.
    resultsTable
        ->horizontalHeader()
        ->setSectionResizeMode(
            QHeaderView::ResizeToContents
        );


    // -------------------------------------------------------------------------
    // MAIN LAYOUT
    // -------------------------------------------------------------------------

    QVBoxLayout *layout =
        new QVBoxLayout(this);


    layout->addLayout(form);

    layout->addWidget(searchButton);

    layout->addWidget(resultsTable);

    layout->addWidget(selectButton);

    layout->addWidget(backButton);


    // -------------------------------------------------------------------------
    // SEARCH BUTTON
    // -------------------------------------------------------------------------

    connect(
        searchButton,
        &QPushButton::clicked,
        this,
        &FlightSearchView::submitSearch
    );


    // -------------------------------------------------------------------------
    // LOAD ALL FLIGHTS FROM DATABASE
    //
    // Empty search fields mean no filter is applied.
    // Therefore this loads every flight when the window first opens.
    // -------------------------------------------------------------------------

    results =
        business.searchFlights(
            "",
            "",
            "",
            ""
        );


    displayFlights(results);
}


// -----------------------------------------------------------------------------
// DISPLAY FLIGHTS
//
// Takes Flight objects returned by the business layer and displays them in the
// Qt table.
// -----------------------------------------------------------------------------

void FlightSearchView::displayFlights(
    const std::vector<Flight>& flights)
{
    // Remove old table contents.
    resultsTable->clearContents();


    // Set number of rows based on number of flights.
    resultsTable->setRowCount(
        static_cast<int>(flights.size())
    );


    for (int i = 0;
         i < static_cast<int>(flights.size());
         i++)
    {
        const Flight& flight =
            flights[i];


        // Airline
        resultsTable->setItem(
            i,
            0,
            new QTableWidgetItem(
                QString::fromStdString(
                    flight.getAirline()
                )
            )
        );


        // Origin
        resultsTable->setItem(
            i,
            1,
            new QTableWidgetItem(
                QString::fromStdString(
                    flight.getOrigin()
                )
            )
        );


        // Destination
        resultsTable->setItem(
            i,
            2,
            new QTableWidgetItem(
                QString::fromStdString(
                    flight.getDestination()
                )
            )
        );


        // Date
        resultsTable->setItem(
            i,
            3,
            new QTableWidgetItem(
                QString::fromStdString(
                    flight.getDate()
                )
            )
        );


        // Price
        resultsTable->setItem(
            i,
            4,
            new QTableWidgetItem(
                "$" +
                QString::number(
                    flight.getPrice(),
                    'f',
                    2
                )
            )
        );


        // Seats remaining
        resultsTable->setItem(
            i,
            5,
            new QTableWidgetItem(
                QString::number(
                    flight.getAvailableSeats()
                )
            )
        );

        resultsTable->setItem(i, 6, new QTableWidgetItem(
            QString::fromStdString(flight.getDepartureTime().empty() ? "Not set" : flight.getDepartureTime())));
        resultsTable->setItem(i, 7, new QTableWidgetItem(
            QString::fromStdString(flight.getArrivalTime().empty() ? "Not set" : flight.getArrivalTime())));
    }
}


// -----------------------------------------------------------------------------
// SEARCH FLIGHTS
//
// Reads the search criteria from the GUI and passes those values through the
// business layer to the database.
// -----------------------------------------------------------------------------

void FlightSearchView::submitSearch()
{
    string origin =
        originBox
            ->text()
            .trimmed()
            .toStdString();


    string destination =
        destinationBox
            ->text()
            .trimmed()
            .toStdString();


    string date =
        dateBox
            ->text()
            .trimmed()
            .toStdString();


    string airline =
        airlineBox
            ->text()
            .trimmed()
            .toStdString();


    // -------------------------------------------------------------------------
    // SEARCH DATABASE THROUGH BUSINESS LAYER
    //
    // Empty fields are allowed.
    // This means users can search using any combination of:
    //
    // origin
    // destination
    // date
    // airline
    //
    // If every field is empty, all flights are returned.
    // -------------------------------------------------------------------------

    results =
        business.searchFlights(
            origin,
            destination,
            date,
            airline
        );


    // Display search results.
    displayFlights(results);


    // Tell user if no flights were found.
    if (results.empty())
    {
        QMessageBox::information(
            this,
            "No Flights",
            "No flights match your search."
        );
    }
}


// -----------------------------------------------------------------------------
// SELECT FLIGHT
//
// Returns the Flight object corresponding to the currently selected row.
// -----------------------------------------------------------------------------

Flight *FlightSearchView::selectedFlight()
{
    int row =
        resultsTable->currentRow();


    // No flight selected.
    if (row < 0)
    {
        QMessageBox::warning(
            this,
            "No Flight Selected",
            "Please select a flight from the list."
        );

        return nullptr;
    }


    // Extra bounds check.
    if (
        row >=
        static_cast<int>(results.size())
    )
    {
        return nullptr;
    }


    // Do not allow booking a full flight.
    if (
        results[row]
            .getAvailableSeats() == 0
    )
    {
        QMessageBox::warning(
            this,
            "Flight Full",
            "This flight has no seats left."
        );

        return nullptr;
    }


    return &results[row];
}