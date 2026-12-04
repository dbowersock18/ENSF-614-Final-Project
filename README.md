# ENSF-614-Final-Project

C++ / Qt 6 flight reservation system using SQLite.

## Run (macOS)

```sh
brew install cmake qt
cmake -S . -B build -DCMAKE_PREFIX_PATH="$(brew --prefix qt)"
cmake --build build --parallel
./build/FlightReservationSystem
```

Run from the project folder. Test logins use the same username and password:
`customer`, `agent`, or `admin`. The customer login uses customer ID 1.

Optional: `./build/seed_database` resets the database to demo data.

## Change a reservation

As an agent, open **Manage Reservations**, load a customer ID, select a reservation,
and click **Change Flight**. Choose an available flight dated today or later.
Existing payments remain unchanged.

Flight times use local 24-hour `HH:mm` format. Older flights show "Not set" until updated.

Monthly promotions are shown once per customer, on their first eligible login each month.
