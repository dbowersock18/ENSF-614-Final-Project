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

    const char* customerSql =
            "CREATE TABLE IF NOT EXISTS Customers ("
            "customerID INTEGER PRIMARY KEY,"
            "firstName TEXT NOT NULL,"
            "lastName TEXT NOT NULL,"
            "email TEXT NOT NULL UNIQUE,"
            "phone TEXT"
            ");";
    sqlite3_exec(db, customerSql, nullptr, nullptr, nullptr);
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


// ---------------- CUSTOMERS ----------------

/*
Uses a prepared statement (? placeholders) instead of building the SQL string by hand,
so names like O'Brien don't break the query.
*/
bool Data::addCustomer(int customerID,
                       const string& firstName,
                       const string& lastName,
                       const string& email,
                       const string& phone)
{
    const char* sql =
        "INSERT INTO Customers (customerID, firstName, lastName, email, phone) "
        "VALUES (?, ?, ?, ?, ?);";

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        cout << "SQL Error: " << sqlite3_errmsg(db) << endl;
        return false;
    }

    sqlite3_bind_int(stmt, 1, customerID);
    sqlite3_bind_text(stmt, 2, firstName.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, lastName.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, email.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, phone.c_str(), -1, SQLITE_TRANSIENT);

    bool ok = (sqlite3_step(stmt) == SQLITE_DONE);
    if (!ok)
    {
        cout << "SQL Error: " << sqlite3_errmsg(db) << endl;
    }
    sqlite3_finalize(stmt);
    return ok;
}

void Data::showCustomers()
{
    const char* sql =
        "SELECT customerID, firstName, lastName, email, phone FROM Customers;";

    char* errMsg = nullptr;

    if (sqlite3_exec(db, sql, printCallback, nullptr, &errMsg) != SQLITE_OK)
    {
        cout << "SQL Error: " << errMsg << endl;
        sqlite3_free(errMsg);
    }
}

bool Data::customerExists(int customerID)
{
    const char* sql = "SELECT 1 FROM Customers WHERE customerID = ?;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        return false;
    }
    sqlite3_bind_int(stmt, 1, customerID);
    bool found = (sqlite3_step(stmt) == SQLITE_ROW);
    sqlite3_finalize(stmt);
    return found;
}

void Data::deleteCustomer(int customerID)
{
    const char* sql = "DELETE FROM Customers WHERE customerID = ?;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        cout << "SQL Error: " << sqlite3_errmsg(db) << endl;
        return;
    }
    sqlite3_bind_int(stmt, 1, customerID);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
}

void Data::clearCustomers()
{
    sqlite3_exec(db, "DELETE FROM Customers;", nullptr, nullptr, nullptr);
}
