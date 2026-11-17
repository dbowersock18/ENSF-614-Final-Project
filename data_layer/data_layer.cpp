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

    const char* reservationSql =
            "CREATE TABLE IF NOT EXISTS Reservations ("
            "reservationID INTEGER PRIMARY KEY AUTOINCREMENT,"
            "customerID INTEGER NOT NULL REFERENCES Customers(customerID),"
            "flightID INTEGER NOT NULL REFERENCES Flights(flightID),"
            "bookingDate TEXT NOT NULL,"
            "status TEXT NOT NULL DEFAULT 'CONFIRMED'" // CONFIRMED or CANCELLED
            ");";
    sqlite3_exec(db, reservationSql, nullptr, nullptr, nullptr);

    const char* paymentSql =
            "CREATE TABLE IF NOT EXISTS Payments ("
            "paymentID INTEGER PRIMARY KEY AUTOINCREMENT,"
            "reservationID INTEGER NOT NULL UNIQUE REFERENCES Reservations(reservationID)," // one payment per reservation
            "amount REAL NOT NULL,"
            "method TEXT NOT NULL," // CREDIT or DEBIT
            "cardLast4 TEXT NOT NULL," // never store the full card number
            "paymentDate TEXT NOT NULL,"
            "status TEXT NOT NULL DEFAULT 'PAID'" // PAID or REFUNDED
            ");";
    sqlite3_exec(db, paymentSql, nullptr, nullptr, nullptr);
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

// ---------------- RESERVATIONS ----------------

/*
Same output format as printCallback, but for prepared statements
(sqlite3_exec can't take ? parameters, so filtered queries need this instead)
*/
static void printStatementRows(sqlite3_stmt* stmt)
{
    int columns = sqlite3_column_count(stmt);
    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        cout << "----------------------------" << endl;
        for (int i = 0; i < columns; i++)
        {
            const unsigned char* value = sqlite3_column_text(stmt, i);
            cout << sqlite3_column_name(stmt, i) << ": "
                 << (value ? (const char*)value : "NULL")
                 << endl;
        }
        cout << "----------------------------" << endl;
    }
}

int Data::getAvailableSeats(int flightID)
{
    const char* sql = "SELECT availableSeats FROM Flights WHERE flightID = ?;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        return -1;
    }
    sqlite3_bind_int(stmt, 1, flightID);
    int seats = -1;
    if (sqlite3_step(stmt) == SQLITE_ROW)
    {
        seats = sqlite3_column_int(stmt, 0);
    }
    sqlite3_finalize(stmt);
    return seats;
}

/*
Booking is two writes (take a seat + insert reservation). They run inside one
transaction so either both happen or neither does - seat counts can't drift.
The seat UPDATE only succeeds if availableSeats > 0, so a full flight can't be overbooked.
*/
int Data::addReservation(int customerID, int flightID, const string& bookingDate)
{
    sqlite3_exec(db, "BEGIN TRANSACTION;", nullptr, nullptr, nullptr);

    // 1. take a seat
    sqlite3_stmt* seatStmt = nullptr;
    sqlite3_prepare_v2(db,
        "UPDATE Flights SET availableSeats = availableSeats - 1 "
        "WHERE flightID = ? AND availableSeats > 0;",
        -1, &seatStmt, nullptr);
    sqlite3_bind_int(seatStmt, 1, flightID);
    sqlite3_step(seatStmt);
    sqlite3_finalize(seatStmt);

    if (sqlite3_changes(db) != 1) // no seat was taken
    {
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return -1;
    }

    // 2. insert the reservation
    sqlite3_stmt* insertStmt = nullptr;
    sqlite3_prepare_v2(db,
        "INSERT INTO Reservations (customerID, flightID, bookingDate, status) "
        "VALUES (?, ?, ?, 'CONFIRMED');",
        -1, &insertStmt, nullptr);
    sqlite3_bind_int(insertStmt, 1, customerID);
    sqlite3_bind_int(insertStmt, 2, flightID);
    sqlite3_bind_text(insertStmt, 3, bookingDate.c_str(), -1, SQLITE_TRANSIENT);
    bool ok = (sqlite3_step(insertStmt) == SQLITE_DONE);
    sqlite3_finalize(insertStmt);

    if (!ok)
    {
        cout << "SQL Error: " << sqlite3_errmsg(db) << endl;
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return -1;
    }

    int reservationID = (int)sqlite3_last_insert_rowid(db);
    sqlite3_exec(db, "COMMIT;", nullptr, nullptr, nullptr);
    return reservationID;
}

string Data::getReservationStatus(int reservationID)
{
    const char* sql = "SELECT status FROM Reservations WHERE reservationID = ?;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        return "";
    }
    sqlite3_bind_int(stmt, 1, reservationID);
    string status = "";
    if (sqlite3_step(stmt) == SQLITE_ROW)
    {
        status = (const char*)sqlite3_column_text(stmt, 0);
    }
    sqlite3_finalize(stmt);
    return status;
}

// Same idea as addReservation: cancel + give the seat back + refund happen together or not at all
bool Data::cancelReservation(int reservationID)
{
    sqlite3_exec(db, "BEGIN TRANSACTION;", nullptr, nullptr, nullptr);

    // 1. mark cancelled (only if currently confirmed)
    sqlite3_stmt* cancelStmt = nullptr;
    sqlite3_prepare_v2(db,
        "UPDATE Reservations SET status = 'CANCELLED' "
        "WHERE reservationID = ? AND status = 'CONFIRMED';",
        -1, &cancelStmt, nullptr);
    sqlite3_bind_int(cancelStmt, 1, reservationID);
    sqlite3_step(cancelStmt);
    sqlite3_finalize(cancelStmt);

    if (sqlite3_changes(db) != 1)
    {
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    // 2. give the seat back to that reservation's flight
    sqlite3_stmt* seatStmt = nullptr;
    sqlite3_prepare_v2(db,
        "UPDATE Flights SET availableSeats = availableSeats + 1 "
        "WHERE flightID = (SELECT flightID FROM Reservations WHERE reservationID = ?) "
        "AND availableSeats < totalSeats;",
        -1, &seatStmt, nullptr);
    sqlite3_bind_int(seatStmt, 1, reservationID);
    sqlite3_step(seatStmt);
    sqlite3_finalize(seatStmt);

    // 3. refund the payment if there was one
    sqlite3_stmt* refundStmt = nullptr;
    sqlite3_prepare_v2(db,
        "UPDATE Payments SET status = 'REFUNDED' "
        "WHERE reservationID = ? AND status = 'PAID';",
        -1, &refundStmt, nullptr);
    sqlite3_bind_int(refundStmt, 1, reservationID);
    sqlite3_step(refundStmt);
    sqlite3_finalize(refundStmt);

    sqlite3_exec(db, "COMMIT;", nullptr, nullptr, nullptr);
    return true;
}

int Data::countActiveReservations(int customerID)
{
    const char* sql =
        "SELECT COUNT(*) FROM Reservations WHERE customerID = ? AND status = 'CONFIRMED';";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        return 0;
    }
    sqlite3_bind_int(stmt, 1, customerID);
    int count = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW)
    {
        count = sqlite3_column_int(stmt, 0);
    }
    sqlite3_finalize(stmt);
    return count;
}

// Joins in the customer name and flight route so the output is readable
static const char* RESERVATION_SELECT =
    "SELECT r.reservationID, "
    "r.customerID, c.firstName || ' ' || c.lastName AS customer, "
    "r.flightID, f.airline, f.origin || ' -> ' || f.destination AS route, "
    "f.date AS flightDate, r.bookingDate, r.status "
    "FROM Reservations r "
    "LEFT JOIN Customers c ON c.customerID = r.customerID "
    "LEFT JOIN Flights f ON f.flightID = r.flightID ";

void Data::showReservations()
{
    string sql = string(RESERVATION_SELECT) + "ORDER BY r.reservationID;";
    char* errMsg = nullptr;

    if (sqlite3_exec(db, sql.c_str(), printCallback, nullptr, &errMsg) != SQLITE_OK)
    {
        cout << "SQL Error: " << errMsg << endl;
        sqlite3_free(errMsg);
    }
}

void Data::showReservationsForCustomer(int customerID)
{
    string sql = string(RESERVATION_SELECT) +
        "WHERE r.customerID = ? ORDER BY r.reservationID;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
    {
        cout << "SQL Error: " << sqlite3_errmsg(db) << endl;
        return;
    }
    sqlite3_bind_int(stmt, 1, customerID);
    printStatementRows(stmt);
    sqlite3_finalize(stmt);
}

void Data::clearReservations()
{
    sqlite3_exec(db, "DELETE FROM Reservations;", nullptr, nullptr, nullptr);
    // restart reservation IDs at 1 (for testing)
    sqlite3_exec(db, "DELETE FROM sqlite_sequence WHERE name = 'Reservations';", nullptr, nullptr, nullptr);
}

// ---------------- PAYMENTS ----------------

double Data::getFlightPriceForReservation(int reservationID)
{
    const char* sql =
        "SELECT f.price FROM Reservations r "
        "JOIN Flights f ON f.flightID = r.flightID "
        "WHERE r.reservationID = ?;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        return -1;
    }
    sqlite3_bind_int(stmt, 1, reservationID);
    double price = -1;
    if (sqlite3_step(stmt) == SQLITE_ROW)
    {
        price = sqlite3_column_double(stmt, 0);
    }
    sqlite3_finalize(stmt);
    return price;
}

string Data::getPaymentStatus(int reservationID)
{
    const char* sql = "SELECT status FROM Payments WHERE reservationID = ?;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        return "";
    }
    sqlite3_bind_int(stmt, 1, reservationID);
    string status = "";
    if (sqlite3_step(stmt) == SQLITE_ROW)
    {
        status = (const char*)sqlite3_column_text(stmt, 0);
    }
    sqlite3_finalize(stmt);
    return status;
}

double Data::getPaymentAmount(int reservationID)
{
    const char* sql = "SELECT amount FROM Payments WHERE reservationID = ?;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        return 0;
    }
    sqlite3_bind_int(stmt, 1, reservationID);
    double amount = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW)
    {
        amount = sqlite3_column_double(stmt, 0);
    }
    sqlite3_finalize(stmt);
    return amount;
}

int Data::addPayment(int reservationID, double amount, const string& method, const string& cardLast4, const string& paymentDate)
{
    const char* sql =
        "INSERT INTO Payments (reservationID, amount, method, cardLast4, paymentDate, status) "
        "VALUES (?, ?, ?, ?, ?, 'PAID');";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        cout << "SQL Error: " << sqlite3_errmsg(db) << endl;
        return -1;
    }
    sqlite3_bind_int(stmt, 1, reservationID);
    sqlite3_bind_double(stmt, 2, amount);
    sqlite3_bind_text(stmt, 3, method.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, cardLast4.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, paymentDate.c_str(), -1, SQLITE_TRANSIENT);

    int paymentID = -1;
    if (sqlite3_step(stmt) == SQLITE_DONE)
    {
        paymentID = (int)sqlite3_last_insert_rowid(db);
    }
    else
    {
        cout << "SQL Error: " << sqlite3_errmsg(db) << endl;
    }
    sqlite3_finalize(stmt);
    return paymentID;
}

void Data::showPayments()
{
    const char* sql =
        "SELECT p.paymentID, p.reservationID, "
        "c.firstName || ' ' || c.lastName AS customer, "
        "printf('%.2f', p.amount) AS amount, p.method, "
        "'**** ' || p.cardLast4 AS card, p.paymentDate, p.status "
        "FROM Payments p "
        "LEFT JOIN Reservations r ON r.reservationID = p.reservationID "
        "LEFT JOIN Customers c ON c.customerID = r.customerID "
        "ORDER BY p.paymentID;";
    char* errMsg = nullptr;

    if (sqlite3_exec(db, sql, printCallback, nullptr, &errMsg) != SQLITE_OK)
    {
        cout << "SQL Error: " << errMsg << endl;
        sqlite3_free(errMsg);
    }
}

void Data::clearPayments()
{
    sqlite3_exec(db, "DELETE FROM Payments;", nullptr, nullptr, nullptr);
    // restart payment IDs at 1 (for testing)
    sqlite3_exec(db, "DELETE FROM sqlite_sequence WHERE name = 'Payments';", nullptr, nullptr, nullptr);
}
