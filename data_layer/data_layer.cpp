#include <iostream>
using namespace std;

#include "data_layer.h"

Data::Data()
{
    // Construction of Database & Population of an example Flighs
    // TODO: will likely make more sense to move this to it's own seperate method
    // TODO: DATABASE DOES NOT GET DELETED! IT KEEPS CONTENTS
    sqlite3_open("market.db", &db);
    const char* sql =
            "CREATE TABLE IF NOT EXISTS Flights ("
            "flightID INTEGER PRIMARY KEY,"
            "airline TEXT NOT NULL,"
            "origin TEXT NOT NULL,"
            "destination TEXT NOT NULL,"
            "date TEXT NOT NULL,"
            "price REAL NOT NULL,"
            "totalSeats INTEGER NOT NULL,"
            "availableSeats INTEGER NOT NULL"
            ");";
    sqlite3_exec(db, sql, nullptr, nullptr, nullptr);
}

Data::~Data()
{
    sqlite3_close(db);
}

void Data::addFlight(int flightID,
               const string& airline,
               const string& origin,
               const string& destination,
               const string& date,
               double price,
               int totalSeats,
               int availableSeats)
{
    string sql =
        "INSERT INTO Flights "
        "(flightID, airline, origin, destination, date, price, totalSeats, availableSeats) "
        "VALUES (" +
        to_string(flightID) + ", '" +
        airline + "', '" +
        origin + "', '" +
        destination + "', '" +
        date + "', " +
        to_string(price) + ", " +
        to_string(totalSeats) + ", " +
        to_string(availableSeats) +
        ");";

    sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);
}

/*
Method is required to be passed to sqlite3, to know how to print the database
TODO: this will likely have to get altered to accomdate different requests? dont understand this 
as well as a guy should
*/
int printCallback(void* data, int argc, char** argv, char** columnNames)
{
    cout << "----------------------------" << endl;

    for (int i = 0; i < argc; i++)
    {
        cout << columnNames[i] << ": "
             << (argv[i] ? argv[i] : "NULL")
             << endl;
    }

    cout << "----------------------------" << endl;

    return 0;
}

void Data::showFlights()
{
    const char* sql =
        "SELECT flightID, airline, origin, destination, date, "
        "price, totalSeats, availableSeats FROM Flights;";

    char* errMsg = nullptr;

    if (sqlite3_exec(db, sql, printCallback, nullptr, &errMsg) != SQLITE_OK)
    {
        cout << "SQL Error: " << errMsg << endl;
        sqlite3_free(errMsg);
    }
}

void Data::deleteLastFlight()
{
    const char* sql =
        "DELETE FROM Flights "
        "WHERE flightID = (SELECT MAX(flightID) FROM Flights);";

    sqlite3_exec(db, sql, nullptr, nullptr, nullptr);
}

void Data::clearFlights()
{
    sqlite3_exec(db, "DELETE FROM Flights;", nullptr, nullptr, nullptr);
}

