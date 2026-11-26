#include "flight_search_view.h"

#include <QVBoxLayout>
#include <QFormLayout>
#include <QMessageBox>
#include <QHeaderView>

#include <string>
#include <vector>

using namespace std;


// -----------------------------------------------------------------------------
// TEMPORARY SAMPLE FLIGHT DATA
// This will eventually be replaced by flights retrieved from the database
// through the business layer.
// -----------------------------------------------------------------------------

std::vector<Flight> getSampleFlights()
{
    std::vector<Flight> all;

    all.push_back(
        Flight(
            1,
            "WestJet",
            "Calgary",
            "Edmonton",
            "2026/11/06",
            400,
            100
        )
    );

    all.push_back(
        Flight(
            3,
            "Air Canada",
            "Calgary",
            "Vancouver",
            "2026/12/01",
            250,
            1
        )
    );

    all.push_back(
        Flight(
            4,
            "WestJet",
            "Calgary",
            "Vancouver",
            "2026/12/02",
            230,
            80
        )
    );

    all.push_back(
        Flight(
            5,
            "Air Canada",
            "Edmonton",
            "Toronto",
            "2026/12/03",
            400,
            150
        )
    );

    return all;
}


// -----------------------------------------------------------------------------
// TEMPORARY SEARCH
// Searches the sample flight data until the database search is implemented.
// Date and airline are optional.
// -----------------------------------------------------------------------------

std::vector<Flight> sampleSearch(
    string origin,
    string destination,
    string date,
    string airline)
{
    std::vector<Flight> all = getSampleFlights();
    std::vector<Flight> found;

    for (int i = 0; i < all.size(); i++)
    {
        Flight f = all[i];

        if (
            f.getOrigin() == origin &&
            f.getDestination() == destination &&
            (date == "" || f.getDate() == date) &&
            (airline == "" || f.getAirline() == airline)
        )
        {
            found.push_back(f);
        }
    }

    return found;
}


// -----------------------------------------------------------------------------
// CONSTRUCTOR
// -----------------------------------------------------------------------------

FlightSearchView::FlightSearchView(Business &business)
    : business(business)
{
    // Search input boxes
    originBox = new QLineEdit;
    destinationBox = new QLineEdit;
    dateBox = new QLineEdit;
    airlineBox = new QLineEdit;


    // Search form
    QFormLayout *form = new QFormLayout;

    form->addRow("Origin:", originBox);
    form->addRow("Destination:", destinationBox);
    form->addRow("Date (YYYY/MM/DD):", dateBox);
    form->addRow("Airline (optional):", airlineBox);


    // Buttons
    QPushButton *searchButton = new QPushButton("Search");

    selectButton = new QPushButton("Book Selected Flight");

    backButton = new QPushButton("Back");


    // Results table
    resultsTable = new QTableWidget(0, 6);

    resultsTable->setHorizontalHeaderLabels(
        {
            "Airline",
            "From",
            "To",
            "Date",
            "Price",
            "Seats Left"
        }
    );

    // Select an entire flight row rather than individual cells
    resultsTable->setSelectionBehavior(
        QAbstractItemView::SelectRows
    );

    // Only allow one row to be selected
    resultsTable->setSelectionMode(
        QAbstractItemView::SingleSelection
    );

    // Prevent users from editing the table
    resultsTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers
    );


    // Main layout
    QVBoxLayout *layout = new QVBoxLayout(this);

    layout->addLayout(form);
    layout->addWidget(searchButton);
    layout->addWidget(resultsTable);
    layout->addWidget(selectButton);
    layout->addWidget(backButton);


    // Search button
    connect(
        searchButton,
        &QPushButton::clicked,
        this,
        &FlightSearchView::submitSearch
    );


    // -------------------------------------------------------------------------
    // LOAD ALL FLIGHTS WHEN THE VIEW FIRST OPENS
    // -------------------------------------------------------------------------

    results = getSampleFlights();

    displayFlights(results);
}


// -----------------------------------------------------------------------------
// DISPLAY FLIGHTS
// Populates the table with whatever flights are passed to this method.
// -----------------------------------------------------------------------------

void FlightSearchView::displayFlights(
    const std::vector<Flight>& flights)
{
    // Remove previous table contents
    resultsTable->clearContents();

    // Make the number of rows match the number of flights
    resultsTable->setRowCount(flights.size());


    for (int i = 0; i < flights.size(); i++)
    {
        const Flight& f = flights[i];


        // Airline
        resultsTable->setItem(
            i,
            0,
            new QTableWidgetItem(
                QString::fromStdString(
                    f.getAirline()
                )
            )
        );


        // Origin
        resultsTable->setItem(
            i,
            1,
            new QTableWidgetItem(
                QString::fromStdString(
                    f.getOrigin()
                )
            )
        );


        // Destination
        resultsTable->setItem(
            i,
            2,
            new QTableWidgetItem(
                QString::fromStdString(
                    f.getDestination()
                )
            )
        );


        // Date
        resultsTable->setItem(
            i,
            3,
            new QTableWidgetItem(
                QString::fromStdString(
                    f.getDate()
                )
            )
        );


        // Price
        resultsTable->setItem(
            i,
            4,
            new QTableWidgetItem(
                "$" + QString::number(
                    f.getPrice(),
                    'f',
                    2
                )
            )
        );


        // Available seats
        resultsTable->setItem(
            i,
            5,
            new QTableWidgetItem(
                QString::number(
                    f.getAvailableSeats()
                )
            )
        );
    }


    // Make the columns fit their contents
    resultsTable->resizeColumnsToContents();
}


// -----------------------------------------------------------------------------
// SEARCH FLIGHTS
// -----------------------------------------------------------------------------

void FlightSearchView::submitSearch()
{
    string origin =
        originBox->text().toStdString();

    string destination =
        destinationBox->text().toStdString();

    string date =
        dateBox->text().toStdString();

    string airline =
        airlineBox->text().toStdString();


    // Origin and destination are required
    if (origin == "" || destination == "")
    {
        QMessageBox::warning(
            this,
            "Invalid Search",
            "Please enter an origin and a destination."
        );

        return;
    }


    // Search sample flight data
    results = sampleSearch(
        origin,
        destination,
        date,
        airline
    );


    // Display the filtered flights
    displayFlights(results);


    // No matching flights
    if (results.size() == 0)
    {
        QMessageBox::information(
            this,
            "No Flights",
            "No flights match your search."
        );

        return;
    }
}


// -----------------------------------------------------------------------------
// SELECT FLIGHT
// Returns the selected Flight object.
// -----------------------------------------------------------------------------

Flight *FlightSearchView::selectedFlight()
{
    int row = resultsTable->currentRow();


    // Nothing selected
    if (row < 0)
    {
        QMessageBox::warning(
            this,
            "No Flight Selected",
            "Please select a flight from the list."
        );

        return nullptr;
    }


    // Safety check
    if (row >= results.size())
    {
        return nullptr;
    }


    // Flight is full
    if (results[row].getAvailableSeats() == 0)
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