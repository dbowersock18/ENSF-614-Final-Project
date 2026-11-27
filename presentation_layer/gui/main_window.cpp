#include "main_window.h"
#include <QMessageBox>
#include <QVBoxLayout>

// -----------------------------------------------------------------------------
// CONSTRUCTOR
// -----------------------------------------------------------------------------

MainWindow::MainWindow()
{
    setWindowTitle(
        "Flight Reservation System");

    // No customer logged in initially.
    currentCustomerID = -1;

    resize(
        800,
        600);

    pages =
        new QStackedWidget;

    setCentralWidget(
        pages);

    // -------------------------------------------------------------------------
    // PAGE 0: LOGIN
    // -------------------------------------------------------------------------

    loginView =
        new LoginView;

    pages->addWidget(
        loginView);

    // -------------------------------------------------------------------------
    // PAGE 1: HOME MENU
    // -------------------------------------------------------------------------

    QWidget *homePage =
        new QWidget;

    welcomeLabel =
        new QLabel;

    searchButton =
        new QPushButton(
            "Search Flights");

    myReservationsButton =
        new QPushButton(
            "My Reservations");

    customersButton =
        new QPushButton(
            "Manage Customers");

    reservationsButton =
        new QPushButton(
            "Manage Reservations");

    flightsButton =
        new QPushButton(
            "Manage Flights");

    QPushButton *logoutButton =
        new QPushButton(
            "Logout");

    QVBoxLayout *homeLayout =
        new QVBoxLayout(
            homePage);

    homeLayout->addWidget(
        welcomeLabel);

    homeLayout->addWidget(
        searchButton);

    homeLayout->addWidget(
        myReservationsButton);

    homeLayout->addWidget(
        customersButton);

    homeLayout->addWidget(
        reservationsButton);

    homeLayout->addWidget(
        flightsButton);

    homeLayout->addStretch();

    homeLayout->addWidget(
        logoutButton);

    pages->addWidget(
        homePage);

    // -------------------------------------------------------------------------
    // PAGE 2: FLIGHT SEARCH
    // -------------------------------------------------------------------------

    flightSearchView =
        new FlightSearchView(
            business);

    pages->addWidget(
        flightSearchView);

    // -------------------------------------------------------------------------
    // PAGE 3: BOOKING
    // -------------------------------------------------------------------------

    bookingView =
        new BookingView(
            business);

    pages->addWidget(
        bookingView);

    // -------------------------------------------------------------------------
    // PAGE 4: PAYMENT
    // -------------------------------------------------------------------------

    paymentView =
        new PaymentView(
            business);

    pages->addWidget(
        paymentView);

    // -------------------------------------------------------------------------
    // PAGE 5: CUSTOMERS / RESERVATIONS
    // -------------------------------------------------------------------------

    customerView =
        new CustomerView(
            business);

    pages->addWidget(
        customerView);

    // -------------------------------------------------------------------------
    // PAGE 6: ADMIN
    // -------------------------------------------------------------------------

    adminView =
        new AdminView(
            business);

    pages->addWidget(
        adminView);

    // -------------------------------------------------------------------------
    // CONNECTIONS
    // -------------------------------------------------------------------------

    connect(
        loginView->loginButton,
        &QPushButton::clicked,
        this,
        &MainWindow::login);

    connect(
        logoutButton,
        &QPushButton::clicked,
        this,
        &MainWindow::logout);

    connect(
        searchButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            pages->setCurrentIndex(2);
        });

    connect(
        flightSearchView->backButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            pages->setCurrentIndex(1);
        });

    connect(
        flightSearchView->selectButton,
        &QPushButton::clicked,
        this,
        &MainWindow::openBooking);

    connect(
        bookingView->backButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            pages->setCurrentIndex(2);
        });

    connect(
        bookingView->paymentButton,
        &QPushButton::clicked,
        this,
        &MainWindow::openPayment);

    connect(
        paymentView->homeButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            pages->setCurrentIndex(1);
        });

    connect(
        myReservationsButton,
        &QPushButton::clicked,
        this,
        &MainWindow::openCustomers);

    connect(
        customersButton,
        &QPushButton::clicked,
        this,
        &MainWindow::openCustomers);

    connect(
        reservationsButton,
        &QPushButton::clicked,
        this,
        &MainWindow::openCustomers);

    connect(
        customerView->backButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            pages->setCurrentIndex(1);
        });

    connect(
        flightsButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            pages->setCurrentIndex(6);
        });

    connect(
        adminView->backButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            pages->setCurrentIndex(1);
        });
}

// -----------------------------------------------------------------------------
// LOGIN
// -----------------------------------------------------------------------------

void MainWindow::login()
{
    role = loginView->checkLogin();

    if (role == "")
    {
        return;
    }


    // Store the customer ID associated with the logged-in account.
    currentCustomerID =
        loginView->getCustomerID();


    showHome();


    // -------------------------------------------------------------------------
    // MONTHLY PROMOTION
    // -------------------------------------------------------------------------

    if (role == "Customer")
    {
        MonthlyPromotionRecord promotion;


        bool promotionAvailable =
            business.getMonthlyPromotionForDisplay(
                currentCustomerID,
                promotion
            );


        if (promotionAvailable)
        {
            // Explain the simulation used for the project demonstration.
            QMessageBox::information(
                this,
                "Monthly Promotion Simulation",
                "For demonstration purposes, the Flight Reservation System "
                "simulates the current date as the first day of the month.\n\n"
                "The promotion selected for this simulated month will be "
                "displayed when the customer logs in."
            );


            // -------------------------------------------------------------
            // BUILD PROMOTION MESSAGE
            // -------------------------------------------------------------

            QString promotionMessage;


            promotionMessage +=
                "MONTHLY PROMOTION\n\n";


            promotionMessage +=
                QString::fromStdString(
                    promotion.description
                );


            promotionMessage +=
                "\n\nPromotion code: " +
                QString::fromStdString(
                    promotion.code
                );


            // -------------------------------------------------------------
            // DISCOUNT
            // -------------------------------------------------------------

            if (promotion.discountType == "PERCENT")
            {
                promotionMessage +=
                    "\nDiscount: " +
                    QString::number(
                        promotion.discountValue,
                        'f',
                        0
                    ) +
                    "% off";
            }
            else
            {
                promotionMessage +=
                    "\nDiscount: $" +
                    QString::number(
                        promotion.discountValue,
                        'f',
                        2
                    ) +
                    " off";
            }


            // -------------------------------------------------------------
            // EXPIRY
            // -------------------------------------------------------------

            promotionMessage +=
                "\nExpires: " +
                QString::fromStdString(
                    promotion.expiryDate
                );


            // -------------------------------------------------------------
            // PAYMENT INSTRUCTIONS
            // -------------------------------------------------------------

            promotionMessage +=
                "\n\nEnter code " +
                QString::fromStdString(
                    promotion.code
                ) +
                " on the Payment screen to apply this discount.";


            // -------------------------------------------------------------
            // DISPLAY PROMOTION
            // -------------------------------------------------------------

            PromotionDialog dialog(
                this,
                promotionMessage
            );


            dialog.exec();
        }
    }
}

// -----------------------------------------------------------------------------
// LOGOUT
// -----------------------------------------------------------------------------

void MainWindow::logout()
{
    role = "";

    currentCustomerID = -1;

    loginView->clear();

    pages->setCurrentIndex(0);
}

// -----------------------------------------------------------------------------
// HOME
// -----------------------------------------------------------------------------

void MainWindow::showHome()
{
    welcomeLabel->setText(
        "Logged in as " +
        role);

    searchButton->setVisible(
        role == "Customer" ||
        role == "Agent");

    myReservationsButton->setVisible(
        role == "Customer");

    customersButton->setVisible(
        role == "Agent");

    reservationsButton->setVisible(
        role == "Agent");

    flightsButton->setVisible(
        role == "Admin");

    pages->setCurrentIndex(1);
}

// -----------------------------------------------------------------------------
// OPEN BOOKING
// -----------------------------------------------------------------------------

void MainWindow::openBooking()
{
    Flight *f =
        flightSearchView->selectedFlight();

    if (f == nullptr)
    {
        return;
    }

    // Only an authenticated customer should create
    // a booking for themselves.
    if (
        role == "Customer" &&
        currentCustomerID <= 0)
    {
        return;
    }

    bookingView->setFlight(
        *f,
        currentCustomerID);

    pages->setCurrentIndex(3);
}

// -----------------------------------------------------------------------------
// OPEN PAYMENT
// -----------------------------------------------------------------------------

void MainWindow::openPayment()
{
    paymentView->setReservation(
        bookingView->reservationID,
        bookingView->price);

    pages->setCurrentIndex(4);
}

// -----------------------------------------------------------------------------
// OPEN CUSTOMERS / RESERVATIONS
// -----------------------------------------------------------------------------

void MainWindow::openCustomers()
{
    customerView->showFor(
        role,
        currentCustomerID);

    pages->setCurrentIndex(5);
}