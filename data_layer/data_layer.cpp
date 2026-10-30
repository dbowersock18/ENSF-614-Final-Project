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
        "id INTEGER PRIMARY KEY,"
        "name TEXT,"
        "price INT"
        ");";
    sqlite3_exec(db, sql, nullptr, nullptr, nullptr);
}

Data::~Data()
{
    sqlite3_close(db);
}

void Data::addFlight(const string& name, int price)
{
    string sql =
        "INSERT INTO Flights (name, price) VALUES ('" +
        name + "', " + to_string(price) + ");";

    sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);
}

/*
Method is required to be passed to sqlite3, to know how to print the database
TODO: this will likely have to get altered to accomdate different requests? dont understand this 
as well as a guy should
*/
static int printCallback(void* data, int argc, char** argv, char** azColName)
{
    for (int i = 0; i < argc; i++)
    {
        cout << azColName[i] << ": "
             << (argv[i] ? argv[i] : "NULL") << " ";
    }

    cout << endl;
    return 0;
}

void Data::showFlights(){
    const char* sql = "SELECT * FROM Flights;";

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
        "WHERE id = (SELECT MAX(id) FROM Flights);";

    sqlite3_exec(db, sql, nullptr, nullptr, nullptr);
}

void Data::clearFlights()
{
    sqlite3_exec(db, "DELETE FROM Flights;", nullptr, nullptr, nullptr);
}

