#include "flight_search_view.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QMessageBox>

// sample flights for testing until the business layer can search the database
// sample flights (same as the test data in main.cpp) until the business layer can search the database
std::vector<Flight> sampleSearch(string origin, string destination, string date, string airline)
{
    std::vector<Flight> all;
    all.push_back(Flight(1, "WestJet", "Calgary", "Edmonton", "2026/11/06", 400, 100));
    all.push_back(Flight(3, "Air Canada", "Calgary", "Vancouver", "2026/12/01", 250, 1));
    all.push_back(Flight(3, "WestJet", "Calgary", "Vancouver", "2026/12/02", 230, 80));
    all.push_back(Flight(4, "Air Canada", "Edmonton", "Toronto", "2026/12/03", 400, 150));

    std::vector<Flight> found;
    for (int i = 0; i < all.size(); i++)
    {
        Flight f = all[i];
        if (f.getOrigin() == origin && f.getDestination() == destination && (date == "" || f.getDate() == date) && (airline == "" || f.getAirline() == airline))
        {
            found.push_back(f);
        }
    }
    return found;
}

FlightSearchView::FlightSearchView(Business &business) : business(business)
{
    originBox = new QLineEdit;
    destinationBox = new QLineEdit;
    dateBox = new QLineEdit;
    airlineBox = new QLineEdit;
    QFormLayout *form = new QFormLayout;
    form->addRow("Origin:", originBox);
    form->addRow("Destination:", destinationBox);
    form->addRow("Date (YYYY/MM/DD):", dateBox);
    form->addRow("Airline (optional):", airlineBox);

    QPushButton *searchButton = new QPushButton("Search");
    resultsTable = new QTableWidget(0, 6);
    resultsTable->setHorizontalHeaderLabels({"Airline", "From", "To", "Date", "Price", "Seats Left"});
    resultsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    selectButton = new QPushButton("Book Selected Flight");
    backButton = new QPushButton("Back");

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(searchButton);
    layout->addWidget(resultsTable);
    layout->addWidget(selectButton);
    layout->addWidget(backButton);

    connect(searchButton, &QPushButton::clicked, this, &FlightSearchView::submitSearch);
}

void FlightSearchView::submitSearch()
{
    string origin = originBox->text().toStdString();
    string destination = destinationBox->text().toStdString();
    string date = dateBox->text().toStdString();
    string airline = airlineBox->text().toStdString();

    if (origin == "" || destination == "")
    {
        QMessageBox::warning(this, "Invalid Search", "Please enter an origin and a destination.");
        return;
    }

    results = sampleSearch(origin, destination, date, airline);
    resultsTable->setRowCount(results.size());
    if (results.size() == 0)
    {
        QMessageBox::information(this, "No Flights", "No flights match your search.");
        return;
    }

    for (int i = 0; i < results.size(); i++)
    {
        Flight f = results[i];
        resultsTable->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(f.getAirline())));
        resultsTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(f.getOrigin())));
        resultsTable->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(f.getDestination())));
        resultsTable->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(f.getDate())));
        resultsTable->setItem(i, 4, new QTableWidgetItem("$" + QString::number(f.getPrice())));
        resultsTable->setItem(i, 5, new QTableWidgetItem(QString::number(f.getAvailableSeats())));
    }
}

// returns the selected flight, or nullptr if none is selected or it is full
Flight *FlightSearchView::selectedFlight()
{
    int row = resultsTable->currentRow();
    if (row < 0)
    {
        QMessageBox::warning(this, "No Flight Selected", "Please select a flight from the list.");
        return nullptr;
    }
    if (results[row].getAvailableSeats() == 0)
    {
        QMessageBox::warning(this, "Flight Full", "This flight has no seats left.");
        return nullptr;
    }
    return &results[row];
}