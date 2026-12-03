#include <iostream>
using namespace std;

#include "data_layer.h"


// ============================================================================
// CONSTRUCTOR
// ============================================================================

Data::Data()
{
    // ------------------------------------------------------------------------
    // OPEN DATABASE
    // ------------------------------------------------------------------------

    // DATABASE DOES NOT GET DELETED.
    // Contents persist between program runs.
    sqlite3_open("market.db", &db);


    // ------------------------------------------------------------------------
    // FLIGHTS TABLE
    // ------------------------------------------------------------------------

    const char *sql =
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

    sqlite3_exec(
        db,
        sql,
        nullptr,
        nullptr,
        nullptr
    );


    // Older databases have no flight times. Leave those values blank until edited.
    sqlite3_exec(db, "ALTER TABLE Flights ADD COLUMN departureTime TEXT NOT NULL DEFAULT '';",
        nullptr, nullptr, nullptr);
    sqlite3_exec(db, "ALTER TABLE Flights ADD COLUMN arrivalTime TEXT NOT NULL DEFAULT '';",
        nullptr, nullptr, nullptr);

    // ------------------------------------------------------------------------
    // CUSTOMERS TABLE
    // ------------------------------------------------------------------------

    const char *customerSql =
        "CREATE TABLE IF NOT EXISTS Customers ("
        "customerID INTEGER PRIMARY KEY,"
        "firstName TEXT NOT NULL,"
        "lastName TEXT NOT NULL,"
        "email TEXT NOT NULL UNIQUE,"
        "phone TEXT"
        ");";

    sqlite3_exec(
        db,
        customerSql,
        nullptr,
        nullptr,
        nullptr
    );


    // ------------------------------------------------------------------------
    // RESERVATIONS TABLE
    // ------------------------------------------------------------------------

    const char *reservationSql =
        "CREATE TABLE IF NOT EXISTS Reservations ("
        "reservationID INTEGER PRIMARY KEY AUTOINCREMENT,"
        "customerID INTEGER NOT NULL REFERENCES Customers(customerID),"
        "flightID INTEGER NOT NULL REFERENCES Flights(flightID),"
        "bookingDate TEXT NOT NULL,"
        "status TEXT NOT NULL DEFAULT 'CONFIRMED'"
        ");";

    sqlite3_exec(
        db,
        reservationSql,
        nullptr,
        nullptr,
        nullptr
    );


    // ------------------------------------------------------------------------
    // PAYMENTS TABLE
    // ------------------------------------------------------------------------

    const char *paymentSql =
        "CREATE TABLE IF NOT EXISTS Payments ("
        "paymentID INTEGER PRIMARY KEY AUTOINCREMENT,"
        "reservationID INTEGER NOT NULL UNIQUE REFERENCES Reservations(reservationID),"
        "amount REAL NOT NULL,"
        "method TEXT NOT NULL,"
        "cardLast4 TEXT NOT NULL,"
        "paymentDate TEXT NOT NULL,"
        "status TEXT NOT NULL DEFAULT 'PAID'"
        ");";

    sqlite3_exec(
        db,
        paymentSql,
        nullptr,
        nullptr,
        nullptr
    );


    // Promotion columns on Payments.
    // ALTER fails harmlessly if the columns already exist.
    sqlite3_exec(
        db,
        "ALTER TABLE Payments ADD COLUMN promoCode TEXT;",
        nullptr,
        nullptr,
        nullptr
    );

    sqlite3_exec(
        db,
        "ALTER TABLE Payments ADD COLUMN discount REAL NOT NULL DEFAULT 0;",
        nullptr,
        nullptr,
        nullptr
    );


    // ------------------------------------------------------------------------
    // PROMOTIONS TABLE
    // ------------------------------------------------------------------------

    const char *promotionSql =
        "CREATE TABLE IF NOT EXISTS Promotions ("
        "code TEXT PRIMARY KEY,"
        "description TEXT,"
        "discountType TEXT NOT NULL,"
        "discountValue REAL NOT NULL,"
        "expiryDate TEXT NOT NULL,"
        "maxUses INTEGER NOT NULL,"
        "timesUsed INTEGER NOT NULL DEFAULT 0,"
        "active INTEGER NOT NULL DEFAULT 1"
        ");";

    sqlite3_exec(
        db,
        promotionSql,
        nullptr,
        nullptr,
        nullptr
    );


    // ------------------------------------------------------------------------
    // MONTHLY PROMOTION HISTORY TABLE
    //
    // Records whether a customer has already been shown a monthly promotion.
    //
    // customerID + monthKey is the primary key so a customer can only receive
    // one monthly promotion notification for a particular month.
    // ------------------------------------------------------------------------

    const char *monthlyPromotionHistorySql =
        "CREATE TABLE IF NOT EXISTS MonthlyPromotionHistory ("
        "customerID INTEGER NOT NULL,"
        "monthKey TEXT NOT NULL,"
        "promoCode TEXT NOT NULL,"
        "shownDate TEXT NOT NULL,"
        "PRIMARY KEY (customerID, monthKey),"
        "FOREIGN KEY (customerID) REFERENCES Customers(customerID),"
        "FOREIGN KEY (promoCode) REFERENCES Promotions(code)"
        ");";

    sqlite3_exec(
        db,
        monthlyPromotionHistorySql,
        nullptr,
        nullptr,
        nullptr
    );
}


// ============================================================================
// DESTRUCTOR
// ============================================================================

Data::~Data()
{
    sqlite3_close(db);
}


// ============================================================================
// FLIGHTS
// ============================================================================

bool Data::addFlight(
    int flightID,
    const string &airline,
    const string &origin,
    const string &destination,
    const string &date,
    double price,
    int totalSeats,
    int availableSeats,
    const string &departureTime,
    const string &arrivalTime)
{
    string sql =
        "INSERT INTO Flights "
        "(flightID, airline, origin, destination, date, price, totalSeats, availableSeats, departureTime, arrivalTime) "
        "VALUES (" +
        to_string(flightID) + ", '" +
        airline + "', '" +
        origin + "', '" +
        destination + "', '" +
        date + "', " +
        to_string(price) + ", " +
        to_string(totalSeats) + ", " +
        to_string(availableSeats) + ", '" + departureTime + "', '" + arrivalTime + "'" +
        ");";

    return sqlite3_exec(
        db,
        sql.c_str(),
        nullptr,
        nullptr,
        nullptr
    ) == SQLITE_OK;
}


/*
Method is required to be passed to sqlite3
to know how to print the database.
*/
int printCallback(
    void *data,
    int argc,
    char **argv,
    char **columnNames)
{
    cout << "----------------------------" << endl;

    for (int i = 0; i < argc; i++)
    {
        cout << columnNames[i]
             << ": "
             << (argv[i] ? argv[i] : "NULL")
             << endl;
    }

    cout << "----------------------------" << endl;

    return 0;
}


bool Data::getFlight(int flightID, FlightRecord &flight)
{
    const char *sql =
        "SELECT flightID, airline, origin, destination, date, price, totalSeats, "
        "availableSeats, departureTime, arrivalTime FROM Flights WHERE flightID = ?;";
    sqlite3_stmt *stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
        return false;

    sqlite3_bind_int(stmt, 1, flightID);
    bool found = (sqlite3_step(stmt) == SQLITE_ROW);
    if (found)
    {
        flight.flightID = sqlite3_column_int(stmt, 0);
        flight.airline = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 1));
        flight.origin = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 2));
        flight.destination = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 3));
        flight.date = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 4));
        flight.price = sqlite3_column_double(stmt, 5);
        flight.totalSeats = sqlite3_column_int(stmt, 6);
        flight.availableSeats = sqlite3_column_int(stmt, 7);
        flight.departureTime = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 8));
        flight.arrivalTime = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 9));
    }
    sqlite3_finalize(stmt);
    return found;
}

void Data::showFlights()
{
    const char *sql =
        "SELECT flightID, airline, origin, destination, date, "
        "price, totalSeats, availableSeats, departureTime, arrivalTime FROM Flights;";

    char *errMsg = nullptr;

    if (
        sqlite3_exec(
            db,
            sql,
            printCallback,
            nullptr,
            &errMsg
        ) != SQLITE_OK
    )
    {
        cout << "SQL Error: "
             << errMsg
             << endl;

        sqlite3_free(errMsg);
    }
}


vector<FlightRecord> Data::searchFlights(
    const string &origin,
    const string &destination,
    const string &date,
    const string &airline)
{
    vector<FlightRecord> flights;

    const char *sql =
        "SELECT flightID, airline, origin, destination, date, "
        "price, totalSeats, availableSeats, departureTime, arrivalTime "
        "FROM Flights "
        "WHERE (? = '' OR origin = ?) "
        "AND (? = '' OR destination = ?) "
        "AND (? = '' OR date = ?) "
        "AND (? = '' OR airline = ?) "
        "ORDER BY date, flightID;";

    sqlite3_stmt *stmt = nullptr;

    if (
        sqlite3_prepare_v2(
            db,
            sql,
            -1,
            &stmt,
            nullptr
        ) != SQLITE_OK
    )
    {
        cout << "SQL Error: "
             << sqlite3_errmsg(db)
             << endl;

        return flights;
    }


    // Origin
    sqlite3_bind_text(
        stmt,
        1,
        origin.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        stmt,
        2,
        origin.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    // Destination
    sqlite3_bind_text(
        stmt,
        3,
        destination.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        stmt,
        4,
        destination.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    // Date
    sqlite3_bind_text(
        stmt,
        5,
        date.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        stmt,
        6,
        date.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    // Airline
    sqlite3_bind_text(
        stmt,
        7,
        airline.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        stmt,
        8,
        airline.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        FlightRecord flight;


        flight.flightID =
            sqlite3_column_int(
                stmt,
                0
            );


        flight.airline =
            reinterpret_cast<const char *>(
                sqlite3_column_text(
                    stmt,
                    1
                )
            );


        flight.origin =
            reinterpret_cast<const char *>(
                sqlite3_column_text(
                    stmt,
                    2
                )
            );


        flight.destination =
            reinterpret_cast<const char *>(
                sqlite3_column_text(
                    stmt,
                    3
                )
            );


        flight.date =
            reinterpret_cast<const char *>(
                sqlite3_column_text(
                    stmt,
                    4
                )
            );


        flight.price =
            sqlite3_column_double(
                stmt,
                5
            );


        flight.totalSeats =
            sqlite3_column_int(
                stmt,
                6
            );


        flight.availableSeats =
            sqlite3_column_int(
                stmt,
                7
            );


        flight.departureTime = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 8));
        flight.arrivalTime = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 9));

        flights.push_back(
            flight
        );
    }


    sqlite3_finalize(
        stmt
    );


    return flights;
}


bool Data::updateFlight(
    int flightID,
    const string &airline,
    const string &origin,
    const string &destination,
    const string &date,
    double price,
    int totalSeats,
    const string &departureTime,
    const string &arrivalTime)
{
    /*
        When totalSeats changes, availableSeats is adjusted
        by the same amount.

        This preserves the number of seats already booked.
    */

    const char *sql =
        "UPDATE Flights "
        "SET airline = ?, "
        "origin = ?, "
        "destination = ?, "
        "date = ?, "
        "price = ?, "
        "availableSeats = availableSeats + (? - totalSeats), "
        "totalSeats = ?, departureTime = ?, arrivalTime = ? "
        "WHERE flightID = ? "
        "AND availableSeats + (? - totalSeats) >= 0;";


    sqlite3_stmt *stmt =
        nullptr;


    if (
        sqlite3_prepare_v2(
            db,
            sql,
            -1,
            &stmt,
            nullptr
        ) != SQLITE_OK
    )
    {
        cout << "SQL Error: "
             << sqlite3_errmsg(db)
             << endl;

        return false;
    }


    sqlite3_bind_text(
        stmt,
        1,
        airline.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    sqlite3_bind_text(
        stmt,
        2,
        origin.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    sqlite3_bind_text(
        stmt,
        3,
        destination.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    sqlite3_bind_text(
        stmt,
        4,
        date.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    sqlite3_bind_double(
        stmt,
        5,
        price
    );


    sqlite3_bind_int(
        stmt,
        6,
        totalSeats
    );


    sqlite3_bind_int(
        stmt,
        7,
        totalSeats
    );


    sqlite3_bind_int(
        stmt,
        10,
        flightID
    );


    sqlite3_bind_int(
        stmt,
        11,
        totalSeats
    );


    sqlite3_bind_text(stmt, 8, departureTime.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 9, arrivalTime.c_str(), -1, SQLITE_TRANSIENT);

    bool success =
        (
            sqlite3_step(stmt) ==
            SQLITE_DONE
        );


    if (!success)
    {
        cout << "SQL Error: "
             << sqlite3_errmsg(db)
             << endl;

        sqlite3_finalize(
            stmt
        );

        return false;
    }


    bool flightUpdated =
        (
            sqlite3_changes(db) ==
            1
        );


    sqlite3_finalize(
        stmt
    );


    return flightUpdated;
}


void Data::deleteLastFlight()
{
    const char *sql =
        "DELETE FROM Flights "
        "WHERE flightID = "
        "(SELECT MAX(flightID) FROM Flights);";


    sqlite3_exec(
        db,
        sql,
        nullptr,
        nullptr,
        nullptr
    );
}


void Data::clearFlights()
{
    sqlite3_exec(
        db,
        "DELETE FROM Flights;",
        nullptr,
        nullptr,
        nullptr
    );
}


bool Data::deleteFlight(
    int flightID)
{
    /*
        Do not permanently delete a flight
        that has reservation history.
    */

    const char *checkSql =
        "SELECT COUNT(*) "
        "FROM Reservations "
        "WHERE flightID = ?;";


    sqlite3_stmt *checkStmt =
        nullptr;


    if (
        sqlite3_prepare_v2(
            db,
            checkSql,
            -1,
            &checkStmt,
            nullptr
        ) != SQLITE_OK
    )
    {
        cout << "SQL Error: "
             << sqlite3_errmsg(db)
             << endl;

        return false;
    }


    sqlite3_bind_int(
        checkStmt,
        1,
        flightID
    );


    int reservationCount =
        0;


    if (
        sqlite3_step(checkStmt) ==
        SQLITE_ROW
    )
    {
        reservationCount =
            sqlite3_column_int(
                checkStmt,
                0
            );
    }


    sqlite3_finalize(
        checkStmt
    );


    if (reservationCount > 0)
    {
        return false;
    }


    const char *deleteSql =
        "DELETE FROM Flights "
        "WHERE flightID = ?;";


    sqlite3_stmt *deleteStmt =
        nullptr;


    if (
        sqlite3_prepare_v2(
            db,
            deleteSql,
            -1,
            &deleteStmt,
            nullptr
        ) != SQLITE_OK
    )
    {
        cout << "SQL Error: "
             << sqlite3_errmsg(db)
             << endl;

        return false;
    }


    sqlite3_bind_int(
        deleteStmt,
        1,
        flightID
    );


    bool success =
        (
            sqlite3_step(deleteStmt) ==
            SQLITE_DONE
        );


    if (!success)
    {
        cout << "SQL Error: "
             << sqlite3_errmsg(db)
             << endl;

        sqlite3_finalize(
            deleteStmt
        );

        return false;
    }


    bool flightDeleted =
        (
            sqlite3_changes(db) ==
            1
        );


    sqlite3_finalize(
        deleteStmt
    );


    return flightDeleted;
}


// ============================================================================
// CUSTOMERS
// ============================================================================

bool Data::addCustomer(
    int customerID,
    const string &firstName,
    const string &lastName,
    const string &email,
    const string &phone)
{
    const char *sql =
        "INSERT INTO Customers "
        "(customerID, firstName, lastName, email, phone) "
        "VALUES (?, ?, ?, ?, ?);";


    sqlite3_stmt *stmt =
        nullptr;


    if (
        sqlite3_prepare_v2(
            db,
            sql,
            -1,
            &stmt,
            nullptr
        ) != SQLITE_OK
    )
    {
        cout << "SQL Error: "
             << sqlite3_errmsg(db)
             << endl;

        return false;
    }


    sqlite3_bind_int(
        stmt,
        1,
        customerID
    );


    sqlite3_bind_text(
        stmt,
        2,
        firstName.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    sqlite3_bind_text(
        stmt,
        3,
        lastName.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    sqlite3_bind_text(
        stmt,
        4,
        email.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    sqlite3_bind_text(
        stmt,
        5,
        phone.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    bool ok =
        (
            sqlite3_step(stmt) ==
            SQLITE_DONE
        );


    if (!ok)
    {
        cout << "SQL Error: "
             << sqlite3_errmsg(db)
             << endl;
    }


    sqlite3_finalize(
        stmt
    );


    return ok;
}


void Data::showCustomers()
{
    const char *sql =
        "SELECT customerID, firstName, lastName, email, phone "
        "FROM Customers;";


    char *errMsg =
        nullptr;


    if (
        sqlite3_exec(
            db,
            sql,
            printCallback,
            nullptr,
            &errMsg
        ) != SQLITE_OK
    )
    {
        cout << "SQL Error: "
             << errMsg
             << endl;

        sqlite3_free(
            errMsg
        );
    }
}


bool Data::customerExists(
    int customerID)
{
    const char *sql =
        "SELECT 1 "
        "FROM Customers "
        "WHERE customerID = ?;";


    sqlite3_stmt *stmt =
        nullptr;


    if (
        sqlite3_prepare_v2(
            db,
            sql,
            -1,
            &stmt,
            nullptr
        ) != SQLITE_OK
    )
    {
        return false;
    }


    sqlite3_bind_int(
        stmt,
        1,
        customerID
    );


    bool found =
        (
            sqlite3_step(stmt) ==
            SQLITE_ROW
        );


    sqlite3_finalize(
        stmt
    );


    return found;
}


bool Data::updateCustomer(
    int customerID,
    const string &firstName,
    const string &lastName,
    const string &email,
    const string &phone)
{
    const char *sql =
        "UPDATE Customers "
        "SET firstName = ?, "
        "lastName = ?, "
        "email = ?, "
        "phone = ? "
        "WHERE customerID = ?;";


    sqlite3_stmt *stmt =
        nullptr;


    if (
        sqlite3_prepare_v2(
            db,
            sql,
            -1,
            &stmt,
            nullptr
        ) != SQLITE_OK
    )
    {
        cout << "SQL Error: "
             << sqlite3_errmsg(db)
             << endl;

        return false;
    }


    sqlite3_bind_text(
        stmt,
        1,
        firstName.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    sqlite3_bind_text(
        stmt,
        2,
        lastName.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    sqlite3_bind_text(
        stmt,
        3,
        email.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    sqlite3_bind_text(
        stmt,
        4,
        phone.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    sqlite3_bind_int(
        stmt,
        5,
        customerID
    );


    bool success =
        (
            sqlite3_step(stmt) ==
            SQLITE_DONE
        );


    if (!success)
    {
        cout << "SQL Error: "
             << sqlite3_errmsg(db)
             << endl;

        sqlite3_finalize(
            stmt
        );

        return false;
    }


    bool customerUpdated =
        (
            sqlite3_changes(db) >
            0
        );


    sqlite3_finalize(
        stmt
    );


    return customerUpdated;
}


void Data::deleteCustomer(
    int customerID)
{
    const char *sql =
        "DELETE FROM Customers "
        "WHERE customerID = ?;";


    sqlite3_stmt *stmt =
        nullptr;


    if (
        sqlite3_prepare_v2(
            db,
            sql,
            -1,
            &stmt,
            nullptr
        ) != SQLITE_OK
    )
    {
        cout << "SQL Error: "
             << sqlite3_errmsg(db)
             << endl;

        return;
    }


    sqlite3_bind_int(
        stmt,
        1,
        customerID
    );


    sqlite3_step(
        stmt
    );


    sqlite3_finalize(
        stmt
    );
}


void Data::clearCustomers()
{
    sqlite3_exec(
        db,
        "DELETE FROM Customers;",
        nullptr,
        nullptr,
        nullptr
    );
}


// ============================================================================
// RESERVATIONS
// ============================================================================

static void printStatementRows(
    sqlite3_stmt *stmt)
{
    int columns =
        sqlite3_column_count(
            stmt
        );


    while (
        sqlite3_step(stmt) ==
        SQLITE_ROW
    )
    {
        cout << "----------------------------" << endl;


        for (
            int i = 0;
            i < columns;
            i++
        )
        {
            const unsigned char *value =
                sqlite3_column_text(
                    stmt,
                    i
                );


            cout << sqlite3_column_name(
                        stmt,
                        i
                    )
                 << ": "
                 << (
                        value
                            ? (const char *)value
                            : "NULL"
                    )
                 << endl;
        }


        cout << "----------------------------" << endl;
    }
}


int Data::getAvailableSeats(
    int flightID)
{
    const char *sql =
        "SELECT availableSeats "
        "FROM Flights "
        "WHERE flightID = ?;";


    sqlite3_stmt *stmt =
        nullptr;


    if (
        sqlite3_prepare_v2(
            db,
            sql,
            -1,
            &stmt,
            nullptr
        ) != SQLITE_OK
    )
    {
        return -1;
    }


    sqlite3_bind_int(
        stmt,
        1,
        flightID
    );


    int seats =
        -1;


    if (
        sqlite3_step(stmt) ==
        SQLITE_ROW
    )
    {
        seats =
            sqlite3_column_int(
                stmt,
                0
            );
    }


    sqlite3_finalize(
        stmt
    );


    return seats;
}


int Data::addReservation(
    int customerID,
    int flightID,
    const string &bookingDate)
{
    sqlite3_exec(
        db,
        "BEGIN TRANSACTION;",
        nullptr,
        nullptr,
        nullptr
    );


    // ------------------------------------------------------------------------
    // TAKE A SEAT
    // ------------------------------------------------------------------------

    sqlite3_stmt *seatStmt =
        nullptr;


    sqlite3_prepare_v2(
        db,
        "UPDATE Flights "
        "SET availableSeats = availableSeats - 1 "
        "WHERE flightID = ? "
        "AND availableSeats > 0;",
        -1,
        &seatStmt,
        nullptr
    );


    sqlite3_bind_int(
        seatStmt,
        1,
        flightID
    );


    sqlite3_step(
        seatStmt
    );


    sqlite3_finalize(
        seatStmt
    );


    if (
        sqlite3_changes(db) !=
        1
    )
    {
        sqlite3_exec(
            db,
            "ROLLBACK;",
            nullptr,
            nullptr,
            nullptr
        );

        return -1;
    }


    // ------------------------------------------------------------------------
    // INSERT RESERVATION
    // ------------------------------------------------------------------------

    sqlite3_stmt *insertStmt =
        nullptr;


    sqlite3_prepare_v2(
        db,
        "INSERT INTO Reservations "
        "(customerID, flightID, bookingDate, status) "
        "VALUES (?, ?, ?, 'CONFIRMED');",
        -1,
        &insertStmt,
        nullptr
    );


    sqlite3_bind_int(
        insertStmt,
        1,
        customerID
    );


    sqlite3_bind_int(
        insertStmt,
        2,
        flightID
    );


    sqlite3_bind_text(
        insertStmt,
        3,
        bookingDate.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    bool ok =
        (
            sqlite3_step(insertStmt) ==
            SQLITE_DONE
        );


    sqlite3_finalize(
        insertStmt
    );


    if (!ok)
    {
        cout << "SQL Error: "
             << sqlite3_errmsg(db)
             << endl;


        sqlite3_exec(
            db,
            "ROLLBACK;",
            nullptr,
            nullptr,
            nullptr
        );


        return -1;
    }


    int reservationID =
        (int)sqlite3_last_insert_rowid(
            db
        );


    sqlite3_exec(
        db,
        "COMMIT;",
        nullptr,
        nullptr,
        nullptr
    );


    return reservationID;
}


string Data::getReservationStatus(
    int reservationID)
{
    const char *sql =
        "SELECT status "
        "FROM Reservations "
        "WHERE reservationID = ?;";


    sqlite3_stmt *stmt =
        nullptr;


    if (
        sqlite3_prepare_v2(
            db,
            sql,
            -1,
            &stmt,
            nullptr
        ) != SQLITE_OK
    )
    {
        return "";
    }


    sqlite3_bind_int(
        stmt,
        1,
        reservationID
    );


    string status =
        "";


    if (
        sqlite3_step(stmt) ==
        SQLITE_ROW
    )
    {
        status =
            (const char *)
                sqlite3_column_text(
                    stmt,
                    0
                );
    }


    sqlite3_finalize(
        stmt
    );


    return status;
}


bool Data::cancelReservation(
    int reservationID)
{
    sqlite3_exec(
        db,
        "BEGIN TRANSACTION;",
        nullptr,
        nullptr,
        nullptr
    );


    // ------------------------------------------------------------------------
    // MARK RESERVATION CANCELLED
    // ------------------------------------------------------------------------

    sqlite3_stmt *cancelStmt =
        nullptr;


    sqlite3_prepare_v2(
        db,
        "UPDATE Reservations "
        "SET status = 'CANCELLED' "
        "WHERE reservationID = ? "
        "AND status = 'CONFIRMED';",
        -1,
        &cancelStmt,
        nullptr
    );


    sqlite3_bind_int(
        cancelStmt,
        1,
        reservationID
    );


    sqlite3_step(
        cancelStmt
    );


    sqlite3_finalize(
        cancelStmt
    );


    if (
        sqlite3_changes(db) !=
        1
    )
    {
        sqlite3_exec(
            db,
            "ROLLBACK;",
            nullptr,
            nullptr,
            nullptr
        );

        return false;
    }


    // ------------------------------------------------------------------------
    // RETURN SEAT
    // ------------------------------------------------------------------------

    sqlite3_stmt *seatStmt =
        nullptr;


    sqlite3_prepare_v2(
        db,
        "UPDATE Flights "
        "SET availableSeats = availableSeats + 1 "
        "WHERE flightID = "
        "(SELECT flightID FROM Reservations WHERE reservationID = ?) "
        "AND availableSeats < totalSeats;",
        -1,
        &seatStmt,
        nullptr
    );


    sqlite3_bind_int(
        seatStmt,
        1,
        reservationID
    );


    sqlite3_step(
        seatStmt
    );


    sqlite3_finalize(
        seatStmt
    );


    // ------------------------------------------------------------------------
    // RETURN PROMO USE
    // ------------------------------------------------------------------------

    sqlite3_stmt *promoStmt =
        nullptr;


    sqlite3_prepare_v2(
        db,
        "UPDATE Promotions "
        "SET timesUsed = timesUsed - 1 "
        "WHERE code = "
        "(SELECT promoCode FROM Payments "
        "WHERE reservationID = ? AND status = 'PAID') "
        "AND timesUsed > 0;",
        -1,
        &promoStmt,
        nullptr
    );


    sqlite3_bind_int(
        promoStmt,
        1,
        reservationID
    );


    sqlite3_step(
        promoStmt
    );


    sqlite3_finalize(
        promoStmt
    );


    // ------------------------------------------------------------------------
    // REFUND PAYMENT
    // ------------------------------------------------------------------------

    sqlite3_stmt *refundStmt =
        nullptr;


    sqlite3_prepare_v2(
        db,
        "UPDATE Payments "
        "SET status = 'REFUNDED' "
        "WHERE reservationID = ? "
        "AND status = 'PAID';",
        -1,
        &refundStmt,
        nullptr
    );


    sqlite3_bind_int(
        refundStmt,
        1,
        reservationID
    );


    sqlite3_step(
        refundStmt
    );


    sqlite3_finalize(
        refundStmt
    );


    sqlite3_exec(
        db,
        "COMMIT;",
        nullptr,
        nullptr,
        nullptr
    );


    return true;
}


bool Data::modifyReservation(
    int reservationID, int oldFlightID, int newFlightID)
{
    if (sqlite3_exec(db, "BEGIN TRANSACTION;", nullptr, nullptr, nullptr) != SQLITE_OK)
        return false;

    sqlite3_stmt *stmt = nullptr;
    bool ok = sqlite3_prepare_v2(db,
        "UPDATE Flights SET availableSeats = availableSeats - 1 "
        "WHERE flightID = ? AND availableSeats > 0;",
        -1, &stmt, nullptr) == SQLITE_OK;
    if (ok)
    {
        sqlite3_bind_int(stmt, 1, newFlightID);
        ok = sqlite3_step(stmt) == SQLITE_DONE && sqlite3_changes(db) == 1;
    }
    sqlite3_finalize(stmt);
    stmt = nullptr;

    // Return the original seat only if taking the replacement seat succeeded.
    if (ok)
    {
        ok = sqlite3_prepare_v2(db,
            "UPDATE Flights SET availableSeats = availableSeats + 1 "
            "WHERE flightID = ? AND availableSeats < totalSeats;",
            -1, &stmt, nullptr) == SQLITE_OK;
        if (ok)
        {
            sqlite3_bind_int(stmt, 1, oldFlightID);
            ok = sqlite3_step(stmt) == SQLITE_DONE && sqlite3_changes(db) == 1;
        }
        sqlite3_finalize(stmt);
        stmt = nullptr;
    }

    if (ok)
    {
        ok = sqlite3_prepare_v2(db,
            "UPDATE Reservations SET flightID = ? WHERE reservationID = ? "
            "AND flightID = ? AND status = 'CONFIRMED';",
            -1, &stmt, nullptr) == SQLITE_OK;
        if (ok)
        {
            sqlite3_bind_int(stmt, 1, newFlightID);
            sqlite3_bind_int(stmt, 2, reservationID);
            sqlite3_bind_int(stmt, 3, oldFlightID);
            ok = sqlite3_step(stmt) == SQLITE_DONE && sqlite3_changes(db) == 1;
        }
        sqlite3_finalize(stmt);
    }

    if (ok && sqlite3_exec(db, "COMMIT;", nullptr, nullptr, nullptr) == SQLITE_OK)
        return true;

    sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
    return false;
}

int Data::countActiveReservations(
    int customerID)
{
    const char *sql =
        "SELECT COUNT(*) "
        "FROM Reservations "
        "WHERE customerID = ? "
        "AND status = 'CONFIRMED';";


    sqlite3_stmt *stmt =
        nullptr;


    if (
        sqlite3_prepare_v2(
            db,
            sql,
            -1,
            &stmt,
            nullptr
        ) != SQLITE_OK
    )
    {
        return 0;
    }


    sqlite3_bind_int(
        stmt,
        1,
        customerID
    );


    int count =
        0;


    if (
        sqlite3_step(stmt) ==
        SQLITE_ROW
    )
    {
        count =
            sqlite3_column_int(
                stmt,
                0
            );
    }


    sqlite3_finalize(
        stmt
    );


    return count;
}


// Joins in customer and flight information
static const char *RESERVATION_SELECT =
    "SELECT r.reservationID, "
    "r.customerID, "
    "c.firstName || ' ' || c.lastName AS customer, "
    "r.flightID, "
    "f.airline, "
    "f.origin || ' -> ' || f.destination AS route, "
    "f.date AS flightDate, "
    "r.bookingDate, "
    "r.status "
    "FROM Reservations r "
    "LEFT JOIN Customers c "
    "ON c.customerID = r.customerID "
    "LEFT JOIN Flights f "
    "ON f.flightID = r.flightID ";


void Data::showReservations()
{
    string sql =
        string(RESERVATION_SELECT) +
        "ORDER BY r.reservationID;";


    char *errMsg =
        nullptr;


    if (
        sqlite3_exec(
            db,
            sql.c_str(),
            printCallback,
            nullptr,
            &errMsg
        ) != SQLITE_OK
    )
    {
        cout << "SQL Error: "
             << errMsg
             << endl;

        sqlite3_free(
            errMsg
        );
    }
}


void Data::showReservationsForCustomer(
    int customerID)
{
    string sql =
        string(RESERVATION_SELECT) +
        "WHERE r.customerID = ? "
        "ORDER BY r.reservationID;";


    sqlite3_stmt *stmt =
        nullptr;


    if (
        sqlite3_prepare_v2(
            db,
            sql.c_str(),
            -1,
            &stmt,
            nullptr
        ) != SQLITE_OK
    )
    {
        cout << "SQL Error: "
             << sqlite3_errmsg(db)
             << endl;

        return;
    }


    sqlite3_bind_int(
        stmt,
        1,
        customerID
    );


    printStatementRows(
        stmt
    );


    sqlite3_finalize(
        stmt
    );
}


vector<ReservationRecord>
Data::getReservationsForCustomer(
    int customerID)
{
    vector<ReservationRecord>
        reservations;


    const char *sql =
        "SELECT "
        "r.reservationID, "
        "r.customerID, "
        "r.flightID, "
        "f.airline, "
        "f.origin, "
        "f.destination, "
        "f.date, "
        "r.bookingDate, "
        "r.status, f.departureTime, f.arrivalTime "
        "FROM Reservations r "
        "LEFT JOIN Flights f "
        "ON f.flightID = r.flightID "
        "WHERE r.customerID = ? "
        "ORDER BY r.reservationID;";


    sqlite3_stmt *stmt =
        nullptr;


    if (
        sqlite3_prepare_v2(
            db,
            sql,
            -1,
            &stmt,
            nullptr
        ) != SQLITE_OK
    )
    {
        cout << "SQL Error: "
             << sqlite3_errmsg(db)
             << endl;

        return reservations;
    }


    sqlite3_bind_int(
        stmt,
        1,
        customerID
    );


    while (
        sqlite3_step(stmt) ==
        SQLITE_ROW
    )
    {
        ReservationRecord reservation;


        reservation.reservationID =
            sqlite3_column_int(
                stmt,
                0
            );


        reservation.customerID =
            sqlite3_column_int(
                stmt,
                1
            );


        reservation.flightID =
            sqlite3_column_int(
                stmt,
                2
            );


        const unsigned char *airline =
            sqlite3_column_text(
                stmt,
                3
            );


        const unsigned char *origin =
            sqlite3_column_text(
                stmt,
                4
            );


        const unsigned char *destination =
            sqlite3_column_text(
                stmt,
                5
            );


        const unsigned char *flightDate =
            sqlite3_column_text(
                stmt,
                6
            );


        const unsigned char *bookingDate =
            sqlite3_column_text(
                stmt,
                7
            );


        const unsigned char *status =
            sqlite3_column_text(
                stmt,
                8
            );


        reservation.airline =
            airline
                ? reinterpret_cast<const char *>(
                      airline
                  )
                : "";


        reservation.origin =
            origin
                ? reinterpret_cast<const char *>(
                      origin
                  )
                : "";


        reservation.destination =
            destination
                ? reinterpret_cast<const char *>(
                      destination
                  )
                : "";


        reservation.flightDate =
            flightDate
                ? reinterpret_cast<const char *>(
                      flightDate
                  )
                : "";


        reservation.bookingDate =
            bookingDate
                ? reinterpret_cast<const char *>(
                      bookingDate
                  )
                : "";


        reservation.status =
            status
                ? reinterpret_cast<const char *>(
                      status
                  )
                : "";


        const unsigned char *departureTime = sqlite3_column_text(stmt, 9);
        const unsigned char *arrivalTime = sqlite3_column_text(stmt, 10);
        reservation.departureTime = departureTime ? reinterpret_cast<const char *>(departureTime) : "";
        reservation.arrivalTime = arrivalTime ? reinterpret_cast<const char *>(arrivalTime) : "";

        reservations.push_back(
            reservation
        );
    }


    sqlite3_finalize(
        stmt
    );


    return reservations;
}


bool Data::getBookingConfirmation(
    int reservationID,
    BookingConfirmationRecord &confirmation)
{
    const char *sql =
        "SELECT "
        "r.reservationID, "
        "r.bookingDate, "
        "r.status, "
        "c.customerID, "
        "c.firstName, "
        "c.lastName, "
        "c.email, "
        "f.flightID, "
        "f.airline, "
        "f.origin, "
        "f.destination, "
        "f.date, "
        "f.price, "
        "p.paymentID, "
        "p.amount, "
        "p.method, "
        "p.cardLast4, "
        "p.paymentDate, "
        "p.status, "
        "p.promoCode, "
        "p.discount, f.departureTime, f.arrivalTime "
        "FROM Reservations r "
        "JOIN Customers c "
        "ON c.customerID = r.customerID "
        "JOIN Flights f "
        "ON f.flightID = r.flightID "
        "LEFT JOIN Payments p "
        "ON p.reservationID = r.reservationID "
        "WHERE r.reservationID = ?;";


    sqlite3_stmt *stmt =
        nullptr;


    if (
        sqlite3_prepare_v2(
            db,
            sql,
            -1,
            &stmt,
            nullptr
        ) != SQLITE_OK
    )
    {
        cout << "SQL Error: "
             << sqlite3_errmsg(db)
             << endl;

        return false;
    }


    sqlite3_bind_int(
        stmt,
        1,
        reservationID
    );


    if (
        sqlite3_step(stmt) !=
        SQLITE_ROW
    )
    {
        sqlite3_finalize(
            stmt
        );

        return false;
    }


    // ------------------------------------------------------------------------
    // RESERVATION
    // ------------------------------------------------------------------------

    confirmation.reservationID =
        sqlite3_column_int(
            stmt,
            0
        );


    const unsigned char *bookingDate =
        sqlite3_column_text(
            stmt,
            1
        );


    const unsigned char *reservationStatus =
        sqlite3_column_text(
            stmt,
            2
        );


    confirmation.bookingDate =
        bookingDate
            ? reinterpret_cast<const char *>(
                  bookingDate
              )
            : "";


    confirmation.reservationStatus =
        reservationStatus
            ? reinterpret_cast<const char *>(
                  reservationStatus
              )
            : "";


    // ------------------------------------------------------------------------
    // CUSTOMER
    // ------------------------------------------------------------------------

    confirmation.customerID =
        sqlite3_column_int(
            stmt,
            3
        );


    const unsigned char *firstName =
        sqlite3_column_text(
            stmt,
            4
        );


    const unsigned char *lastName =
        sqlite3_column_text(
            stmt,
            5
        );


    const unsigned char *email =
        sqlite3_column_text(
            stmt,
            6
        );


    confirmation.customerFirstName =
        firstName
            ? reinterpret_cast<const char *>(
                  firstName
              )
            : "";


    confirmation.customerLastName =
        lastName
            ? reinterpret_cast<const char *>(
                  lastName
              )
            : "";


    confirmation.customerEmail =
        email
            ? reinterpret_cast<const char *>(
                  email
              )
            : "";


    // ------------------------------------------------------------------------
    // FLIGHT
    // ------------------------------------------------------------------------

    confirmation.flightID =
        sqlite3_column_int(
            stmt,
            7
        );


    const unsigned char *airline =
        sqlite3_column_text(
            stmt,
            8
        );


    const unsigned char *origin =
        sqlite3_column_text(
            stmt,
            9
        );


    const unsigned char *destination =
        sqlite3_column_text(
            stmt,
            10
        );


    const unsigned char *flightDate =
        sqlite3_column_text(
            stmt,
            11
        );


    confirmation.airline =
        airline
            ? reinterpret_cast<const char *>(
                  airline
              )
            : "";


    confirmation.origin =
        origin
            ? reinterpret_cast<const char *>(
                  origin
              )
            : "";


    confirmation.destination =
        destination
            ? reinterpret_cast<const char *>(
                  destination
              )
            : "";


    confirmation.flightDate =
        flightDate
            ? reinterpret_cast<const char *>(
                  flightDate
              )
            : "";


    confirmation.departureTime = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 21));
    confirmation.arrivalTime = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 22));

    confirmation.flightPrice =
        sqlite3_column_double(
            stmt,
            12
        );


    // ------------------------------------------------------------------------
    // PAYMENT
    // ------------------------------------------------------------------------

    confirmation.hasPayment =
        (
            sqlite3_column_type(
                stmt,
                13
            ) != SQLITE_NULL
        );


    if (
        confirmation.hasPayment
    )
    {
        confirmation.paymentID =
            sqlite3_column_int(
                stmt,
                13
            );


        confirmation.amountPaid =
            sqlite3_column_double(
                stmt,
                14
            );


        const unsigned char *paymentMethod =
            sqlite3_column_text(
                stmt,
                15
            );


        const unsigned char *cardLast4 =
            sqlite3_column_text(
                stmt,
                16
            );


        const unsigned char *paymentDate =
            sqlite3_column_text(
                stmt,
                17
            );


        const unsigned char *paymentStatus =
            sqlite3_column_text(
                stmt,
                18
            );


        const unsigned char *promoCode =
            sqlite3_column_text(
                stmt,
                19
            );


        confirmation.paymentMethod =
            paymentMethod
                ? reinterpret_cast<const char *>(
                      paymentMethod
                  )
                : "";


        confirmation.cardLast4 =
            cardLast4
                ? reinterpret_cast<const char *>(
                      cardLast4
                  )
                : "";


        confirmation.paymentDate =
            paymentDate
                ? reinterpret_cast<const char *>(
                      paymentDate
                  )
                : "";


        confirmation.paymentStatus =
            paymentStatus
                ? reinterpret_cast<const char *>(
                      paymentStatus
                  )
                : "";


        confirmation.promoCode =
            promoCode
                ? reinterpret_cast<const char *>(
                      promoCode
                  )
                : "";


        confirmation.discount =
            sqlite3_column_double(
                stmt,
                20
            );
    }
    else
    {
        confirmation.paymentID =
            -1;

        confirmation.amountPaid =
            0.0;

        confirmation.paymentMethod =
            "";

        confirmation.cardLast4 =
            "";

        confirmation.paymentDate =
            "";

        confirmation.paymentStatus =
            "UNPAID";

        confirmation.promoCode =
            "";

        confirmation.discount =
            0.0;
    }


    sqlite3_finalize(
        stmt
    );


    return true;
}


void Data::clearReservations()
{
    sqlite3_exec(
        db,
        "DELETE FROM Reservations;",
        nullptr,
        nullptr,
        nullptr
    );


    sqlite3_exec(
        db,
        "DELETE FROM sqlite_sequence "
        "WHERE name = 'Reservations';",
        nullptr,
        nullptr,
        nullptr
    );
}


// ============================================================================
// PAYMENTS
// ============================================================================

double Data::getFlightPriceForReservation(
    int reservationID)
{
    const char *sql =
        "SELECT f.price "
        "FROM Reservations r "
        "JOIN Flights f "
        "ON f.flightID = r.flightID "
        "WHERE r.reservationID = ?;";


    sqlite3_stmt *stmt =
        nullptr;


    if (
        sqlite3_prepare_v2(
            db,
            sql,
            -1,
            &stmt,
            nullptr
        ) != SQLITE_OK
    )
    {
        return -1;
    }


    sqlite3_bind_int(
        stmt,
        1,
        reservationID
    );


    double price =
        -1;


    if (
        sqlite3_step(stmt) ==
        SQLITE_ROW
    )
    {
        price =
            sqlite3_column_double(
                stmt,
                0
            );
    }


    sqlite3_finalize(
        stmt
    );


    return price;
}


string Data::getPaymentStatus(
    int reservationID)
{
    const char *sql =
        "SELECT status "
        "FROM Payments "
        "WHERE reservationID = ?;";


    sqlite3_stmt *stmt =
        nullptr;


    if (
        sqlite3_prepare_v2(
            db,
            sql,
            -1,
            &stmt,
            nullptr
        ) != SQLITE_OK
    )
    {
        return "";
    }


    sqlite3_bind_int(
        stmt,
        1,
        reservationID
    );


    string status =
        "";


    if (
        sqlite3_step(stmt) ==
        SQLITE_ROW
    )
    {
        status =
            (const char *)
                sqlite3_column_text(
                    stmt,
                    0
                );
    }


    sqlite3_finalize(
        stmt
    );


    return status;
}


double Data::getPaymentAmount(
    int reservationID)
{
    const char *sql =
        "SELECT amount "
        "FROM Payments "
        "WHERE reservationID = ?;";


    sqlite3_stmt *stmt =
        nullptr;


    if (
        sqlite3_prepare_v2(
            db,
            sql,
            -1,
            &stmt,
            nullptr
        ) != SQLITE_OK
    )
    {
        return 0;
    }


    sqlite3_bind_int(
        stmt,
        1,
        reservationID
    );


    double amount =
        0;


    if (
        sqlite3_step(stmt) ==
        SQLITE_ROW
    )
    {
        amount =
            sqlite3_column_double(
                stmt,
                0
            );
    }


    sqlite3_finalize(
        stmt
    );


    return amount;
}


int Data::addPayment(
    int reservationID,
    double amount,
    const string &method,
    const string &cardLast4,
    const string &paymentDate,
    const string &promoCode,
    double discount)
{
    sqlite3_exec(
        db,
        "BEGIN TRANSACTION;",
        nullptr,
        nullptr,
        nullptr
    );


    // ------------------------------------------------------------------------
    // COUNT PROMO USE
    // ------------------------------------------------------------------------

    if (!promoCode.empty())
    {
        sqlite3_stmt *promoStmt =
            nullptr;


        sqlite3_prepare_v2(
            db,
            "UPDATE Promotions "
            "SET timesUsed = timesUsed + 1 "
            "WHERE code = ? "
            "AND active = 1 "
            "AND timesUsed < maxUses;",
            -1,
            &promoStmt,
            nullptr
        );


        sqlite3_bind_text(
            promoStmt,
            1,
            promoCode.c_str(),
            -1,
            SQLITE_TRANSIENT
        );


        sqlite3_step(
            promoStmt
        );


        sqlite3_finalize(
            promoStmt
        );


        if (
            sqlite3_changes(db) !=
            1
        )
        {
            sqlite3_exec(
                db,
                "ROLLBACK;",
                nullptr,
                nullptr,
                nullptr
            );


            return -1;
        }
    }


    // ------------------------------------------------------------------------
    // INSERT PAYMENT
    // ------------------------------------------------------------------------

    const char *sql =
        "INSERT INTO Payments "
        "(reservationID, amount, method, cardLast4, "
        "paymentDate, status, promoCode, discount) "
        "VALUES (?, ?, ?, ?, ?, 'PAID', ?, ?);";


    sqlite3_stmt *stmt =
        nullptr;


    if (
        sqlite3_prepare_v2(
            db,
            sql,
            -1,
            &stmt,
            nullptr
        ) != SQLITE_OK
    )
    {
        cout << "SQL Error: "
             << sqlite3_errmsg(db)
             << endl;


        sqlite3_exec(
            db,
            "ROLLBACK;",
            nullptr,
            nullptr,
            nullptr
        );


        return -1;
    }


    sqlite3_bind_int(
        stmt,
        1,
        reservationID
    );


    sqlite3_bind_double(
        stmt,
        2,
        amount
    );


    sqlite3_bind_text(
        stmt,
        3,
        method.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    sqlite3_bind_text(
        stmt,
        4,
        cardLast4.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    sqlite3_bind_text(
        stmt,
        5,
        paymentDate.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    if (promoCode.empty())
    {
        sqlite3_bind_null(
            stmt,
            6
        );
    }
    else
    {
        sqlite3_bind_text(
            stmt,
            6,
            promoCode.c_str(),
            -1,
            SQLITE_TRANSIENT
        );
    }


    sqlite3_bind_double(
        stmt,
        7,
        discount
    );


    int paymentID =
        -1;


    if (
        sqlite3_step(stmt) ==
        SQLITE_DONE
    )
    {
        paymentID =
            (int)sqlite3_last_insert_rowid(
                db
            );
    }
    else
    {
        cout << "SQL Error: "
             << sqlite3_errmsg(db)
             << endl;
    }


    sqlite3_finalize(
        stmt
    );


    sqlite3_exec(
        db,
        paymentID > 0
            ? "COMMIT;"
            : "ROLLBACK;",
        nullptr,
        nullptr,
        nullptr
    );


    return paymentID;
}


void Data::showPayments()
{
    const char *sql =
        "SELECT "
        "p.paymentID, "
        "p.reservationID, "
        "c.firstName || ' ' || c.lastName AS customer, "
        "printf('%.2f', p.amount) AS amount, "
        "COALESCE(p.promoCode, '-') AS promoCode, "
        "printf('%.2f', p.discount) AS discount, "
        "p.method, "
        "'**** ' || p.cardLast4 AS card, "
        "p.paymentDate, "
        "p.status "
        "FROM Payments p "
        "LEFT JOIN Reservations r "
        "ON r.reservationID = p.reservationID "
        "LEFT JOIN Customers c "
        "ON c.customerID = r.customerID "
        "ORDER BY p.paymentID;";


    char *errMsg =
        nullptr;


    if (
        sqlite3_exec(
            db,
            sql,
            printCallback,
            nullptr,
            &errMsg
        ) != SQLITE_OK
    )
    {
        cout << "SQL Error: "
             << errMsg
             << endl;


        sqlite3_free(
            errMsg
        );
    }
}


void Data::clearPayments()
{
    sqlite3_exec(
        db,
        "DELETE FROM Payments;",
        nullptr,
        nullptr,
        nullptr
    );


    sqlite3_exec(
        db,
        "DELETE FROM sqlite_sequence "
        "WHERE name = 'Payments';",
        nullptr,
        nullptr,
        nullptr
    );
}


// ============================================================================
// PROMOTIONS
// ============================================================================

bool Data::getMonthlyPromotionForDisplay(
    int customerID,
    const string &today,
    MonthlyPromotionRecord &promotion)
{
    // Date must use YYYY/MM/DD format.
    if (today.length() != 10)
    {
        return false;
    }

    // The Business layer supplies a simulated first-of-month date.
    string day = today.substr(8, 2);

    if (day != "01")
    {
        return false;
    }

    // Example:
    // today    = 2026/11/01
    // monthKey = 2026/11
    string monthKey = today.substr(0, 7);


    // -------------------------------------------------------------------------
    // CHECK FOR THE PROMOTION ALREADY SELECTED THIS MONTH
    // -------------------------------------------------------------------------

    const char *existingSql =
        "SELECT "
        "p.code, "
        "p.description, "
        "p.discountType, "
        "p.discountValue, "
        "p.expiryDate "
        "FROM MonthlyPromotionHistory h "
        "JOIN Promotions p "
        "ON p.code = h.promoCode "
        "WHERE h.customerID = ? "
        "AND h.monthKey = ?;";


    sqlite3_stmt *existingStmt = nullptr;


    if (
        sqlite3_prepare_v2(
            db,
            existingSql,
            -1,
            &existingStmt,
            nullptr
        ) != SQLITE_OK
    )
    {
        cout << "SQL Error: "
             << sqlite3_errmsg(db)
             << endl;

        return false;
    }


    sqlite3_bind_int(
        existingStmt,
        1,
        customerID
    );


    sqlite3_bind_text(
        existingStmt,
        2,
        monthKey.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    // If a promotion was already selected this month,
    // return that same promotion again.
    if (sqlite3_step(existingStmt) == SQLITE_ROW)
    {
        const unsigned char *code =
            sqlite3_column_text(
                existingStmt,
                0
            );


        const unsigned char *description =
            sqlite3_column_text(
                existingStmt,
                1
            );


        const unsigned char *discountType =
            sqlite3_column_text(
                existingStmt,
                2
            );


        const unsigned char *expiryDate =
            sqlite3_column_text(
                existingStmt,
                4
            );


        promotion.code =
            code
                ? reinterpret_cast<const char *>(code)
                : "";


        promotion.description =
            description
                ? reinterpret_cast<const char *>(description)
                : "";


        promotion.discountType =
            discountType
                ? reinterpret_cast<const char *>(discountType)
                : "";


        promotion.discountValue =
            sqlite3_column_double(
                existingStmt,
                3
            );


        promotion.expiryDate =
            expiryDate
                ? reinterpret_cast<const char *>(expiryDate)
                : "";


        sqlite3_finalize(
            existingStmt
        );


        return true;
    }


    sqlite3_finalize(
        existingStmt
    );


    // -------------------------------------------------------------------------
    // SELECT A RANDOM ELIGIBLE PROMOTION
    // -------------------------------------------------------------------------

    const char *promotionSql =
        "SELECT "
        "code, "
        "description, "
        "discountType, "
        "discountValue, "
        "expiryDate "
        "FROM Promotions "
        "WHERE active = 1 "
        "AND expiryDate >= ? "
        "AND timesUsed < maxUses "
        "ORDER BY RANDOM() "
        "LIMIT 1;";


    sqlite3_stmt *promotionStmt = nullptr;


    if (
        sqlite3_prepare_v2(
            db,
            promotionSql,
            -1,
            &promotionStmt,
            nullptr
        ) != SQLITE_OK
    )
    {
        cout << "SQL Error: "
             << sqlite3_errmsg(db)
             << endl;

        return false;
    }


    sqlite3_bind_text(
        promotionStmt,
        1,
        today.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    if (sqlite3_step(promotionStmt) != SQLITE_ROW)
    {
        sqlite3_finalize(
            promotionStmt
        );

        return false;
    }


    const unsigned char *code =
        sqlite3_column_text(
            promotionStmt,
            0
        );


    const unsigned char *description =
        sqlite3_column_text(
            promotionStmt,
            1
        );


    const unsigned char *discountType =
        sqlite3_column_text(
            promotionStmt,
            2
        );


    const unsigned char *expiryDate =
        sqlite3_column_text(
            promotionStmt,
            4
        );


    promotion.code =
        code
            ? reinterpret_cast<const char *>(code)
            : "";


    promotion.description =
        description
            ? reinterpret_cast<const char *>(description)
            : "";


    promotion.discountType =
        discountType
            ? reinterpret_cast<const char *>(discountType)
            : "";


    promotion.discountValue =
        sqlite3_column_double(
            promotionStmt,
            3
        );


    promotion.expiryDate =
        expiryDate
            ? reinterpret_cast<const char *>(expiryDate)
            : "";


    sqlite3_finalize(
        promotionStmt
    );


    // -------------------------------------------------------------------------
    // SAVE THE MONTHLY PROMOTION SELECTION
    // -------------------------------------------------------------------------

    const char *insertSql =
        "INSERT INTO MonthlyPromotionHistory "
        "(customerID, monthKey, promoCode, shownDate) "
        "VALUES (?, ?, ?, ?);";


    sqlite3_stmt *insertStmt = nullptr;


    if (
        sqlite3_prepare_v2(
            db,
            insertSql,
            -1,
            &insertStmt,
            nullptr
        ) != SQLITE_OK
    )
    {
        cout << "SQL Error: "
             << sqlite3_errmsg(db)
             << endl;

        return false;
    }


    sqlite3_bind_int(
        insertStmt,
        1,
        customerID
    );


    sqlite3_bind_text(
        insertStmt,
        2,
        monthKey.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    sqlite3_bind_text(
        insertStmt,
        3,
        promotion.code.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    sqlite3_bind_text(
        insertStmt,
        4,
        today.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    bool inserted =
        (
            sqlite3_step(insertStmt) ==
            SQLITE_DONE
        );


    if (!inserted)
    {
        cout << "SQL Error: "
             << sqlite3_errmsg(db)
             << endl;
    }


    sqlite3_finalize(
        insertStmt
    );


    return inserted;
}


bool Data::addPromotion(
    const string &code,
    const string &description,
    const string &discountType,
    double discountValue,
    const string &expiryDate,
    int maxUses)
{
    const char *sql =
        "INSERT INTO Promotions "
        "(code, description, discountType, discountValue, "
        "expiryDate, maxUses, timesUsed, active) "
        "VALUES (?, ?, ?, ?, ?, ?, 0, 1);";


    sqlite3_stmt *stmt =
        nullptr;


    if (
        sqlite3_prepare_v2(
            db,
            sql,
            -1,
            &stmt,
            nullptr
        ) != SQLITE_OK
    )
    {
        cout << "SQL Error: "
             << sqlite3_errmsg(db)
             << endl;

        return false;
    }


    sqlite3_bind_text(
        stmt,
        1,
        code.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    sqlite3_bind_text(
        stmt,
        2,
        description.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    sqlite3_bind_text(
        stmt,
        3,
        discountType.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    sqlite3_bind_double(
        stmt,
        4,
        discountValue
    );


    sqlite3_bind_text(
        stmt,
        5,
        expiryDate.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    sqlite3_bind_int(
        stmt,
        6,
        maxUses
    );


    bool ok =
        (
            sqlite3_step(stmt) ==
            SQLITE_DONE
        );


    if (!ok)
    {
        cout << "SQL Error: "
             << sqlite3_errmsg(db)
             << endl;
    }


    sqlite3_finalize(
        stmt
    );


    return ok;
}


bool Data::getPromotion(
    const string &code,
    string &description,
    string &discountType,
    double &discountValue,
    string &expiryDate,
    int &maxUses,
    int &timesUsed,
    bool &active)
{
    const char *sql =
        "SELECT "
        "description, "
        "discountType, "
        "discountValue, "
        "expiryDate, "
        "maxUses, "
        "timesUsed, "
        "active "
        "FROM Promotions "
        "WHERE code = ?;";


    sqlite3_stmt *stmt =
        nullptr;


    if (
        sqlite3_prepare_v2(
            db,
            sql,
            -1,
            &stmt,
            nullptr
        ) != SQLITE_OK
    )
    {
        return false;
    }


    sqlite3_bind_text(
        stmt,
        1,
        code.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    bool found =
        false;


    if (
        sqlite3_step(stmt) ==
        SQLITE_ROW
    )
    {
        const unsigned char *desc =
            sqlite3_column_text(
                stmt,
                0
            );


        description =
            desc
                ? (const char *)desc
                : "";


        const unsigned char *type =
            sqlite3_column_text(
                stmt,
                1
            );


        discountType =
            type
                ? (const char *)type
                : "";


        discountValue =
            sqlite3_column_double(
                stmt,
                2
            );


        const unsigned char *expiry =
            sqlite3_column_text(
                stmt,
                3
            );


        expiryDate =
            expiry
                ? (const char *)expiry
                : "";


        maxUses =
            sqlite3_column_int(
                stmt,
                4
            );


        timesUsed =
            sqlite3_column_int(
                stmt,
                5
            );


        active =
            (
                sqlite3_column_int(
                    stmt,
                    6
                ) ==
                1
            );


        found =
            true;
    }


    sqlite3_finalize(
        stmt
    );


    return found;
}


bool Data::deactivatePromotion(
    const string &code)
{
    const char *sql =
        "UPDATE Promotions "
        "SET active = 0 "
        "WHERE code = ?;";


    sqlite3_stmt *stmt =
        nullptr;


    if (
        sqlite3_prepare_v2(
            db,
            sql,
            -1,
            &stmt,
            nullptr
        ) != SQLITE_OK
    )
    {
        cout << "SQL Error: "
             << sqlite3_errmsg(db)
             << endl;

        return false;
    }


    sqlite3_bind_text(
        stmt,
        1,
        code.c_str(),
        -1,
        SQLITE_TRANSIENT
    );


    sqlite3_step(
        stmt
    );


    sqlite3_finalize(
        stmt
    );


    return (
        sqlite3_changes(db) ==
        1
    );
}


void Data::showPromotions()
{
    const char *sql =
        "SELECT "
        "code, "
        "description, "
        "discountType, "
        "CASE discountType "
        "WHEN 'PERCENT' "
        "THEN printf('%g%% off', discountValue) "
        "ELSE printf('$%.2f off', discountValue) "
        "END AS discount, "
        "expiryDate, "
        "timesUsed || ' / ' || maxUses AS used, "
        "CASE active "
        "WHEN 1 THEN 'ACTIVE' "
        "ELSE 'INACTIVE' "
        "END AS status "
        "FROM Promotions "
        "ORDER BY code;";


    char *errMsg =
        nullptr;


    if (
        sqlite3_exec(
            db,
            sql,
            printCallback,
            nullptr,
            &errMsg
        ) != SQLITE_OK
    )
    {
        cout << "SQL Error: "
             << errMsg
             << endl;


        sqlite3_free(
            errMsg
        );
    }
}


void Data::clearPromotions()
{
    // Delete history first because it references Promotions.
    sqlite3_exec(
        db,
        "DELETE FROM MonthlyPromotionHistory;",
        nullptr,
        nullptr,
        nullptr
    );


    sqlite3_exec(
        db,
        "DELETE FROM Promotions;",
        nullptr,
        nullptr,
        nullptr
    );
}
