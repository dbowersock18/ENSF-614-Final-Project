#include <iostream>
using namespace std;

#include "data_layer.h"

Data::Data()
{
    // Construction of Database & Population of an example Flighs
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

void Data::printTestData(){
    cout << "printing test data" << endl;
}

