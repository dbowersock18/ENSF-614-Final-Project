#include "main_window.h"
#include <QVBoxLayout>
#include <cstdlib>
#include <ctime>

// sample promotions until the business layer picks the monthly promotion
QString samplePromotion()
{
    QString promotions[3] = {"10% off any flight with code SAVE10",
                             "$50 off your next booking with code FIFTY",
                             "15% off spring flights with code SPRING"};
    srand(time(0));
    return promotions[rand() % 3];
}

MainWindow::MainWindow()
{
    setWindowTitle("Flight Reservation System");
    promotionShown = false;
    resize(800, 600);
    pages = new QStackedWidget;
    setCentralWidget(pages);

    // page 0: login
    loginView = new LoginView;
    pages->addWidget(loginView);

    // page 1: home menu, buttons are shown or hidden based on the role
    QWidget *homePage = new QWidget;
    welcomeLabel = new QLabel;
    searchButton = new QPushButton("Search Flights");
    myReservationsButton = new QPushButton("My Reservations");
    customersButton = new QPushButton("Manage Customers");
    reservationsButton = new QPushButton("Manage Reservations");
    flightsButton = new QPushButton("Manage Flights");
    QPushButton *logoutButton = new QPushButton("Logout");

    QVBoxLayout *homeLayout = new QVBoxLayout(homePage);
    homeLayout->addWidget(welcomeLabel);
    homeLayout->addWidget(searchButton);
    homeLayout->addWidget(myReservationsButton);
    homeLayout->addWidget(customersButton);
    homeLayout->addWidget(reservationsButton);
    homeLayout->addWidget(flightsButton);
    homeLayout->addStretch();
    homeLayout->addWidget(logoutButton);
    pages->addWidget(homePage);

    // page 2: flight search
    flightSearchView = new FlightSearchView(business);
    pages->addWidget(flightSearchView);

    // page 3: booking
    bookingView = new BookingView(business);
    pages->addWidget(bookingView);

    // page 4: payment
    paymentView = new PaymentView(business);
    pages->addWidget(paymentView);

    // page 5: customers and reservations
    customerView = new CustomerView(business);
    pages->addWidget(customerView);

    // page 6: admin flight management
    adminView = new AdminView(business);
    pages->addWidget(adminView);

    connect(loginView->loginButton, &QPushButton::clicked, this, &MainWindow::login);
    connect(logoutButton, &QPushButton::clicked, this, &MainWindow::logout);
    connect(searchButton, &QPushButton::clicked, this, [this]()
            { pages->setCurrentIndex(2); });
    connect(flightSearchView->backButton, &QPushButton::clicked, this, [this]()
            { pages->setCurrentIndex(1); });
    connect(flightSearchView->selectButton, &QPushButton::clicked, this, &MainWindow::openBooking);
    connect(bookingView->backButton, &QPushButton::clicked, this, [this]()
            { pages->setCurrentIndex(2); });
    connect(bookingView->paymentButton, &QPushButton::clicked, this, &MainWindow::openPayment);
    connect(paymentView->homeButton, &QPushButton::clicked, this, [this]()
            { pages->setCurrentIndex(1); });
    connect(myReservationsButton, &QPushButton::clicked, this, &MainWindow::openCustomers);
    connect(customersButton, &QPushButton::clicked, this, &MainWindow::openCustomers);
    connect(reservationsButton, &QPushButton::clicked, this, &MainWindow::openCustomers);
    connect(customerView->backButton, &QPushButton::clicked, this, [this]()
            { pages->setCurrentIndex(1); });
    connect(flightsButton, &QPushButton::clicked, this, [this]()
            { pages->setCurrentIndex(6); });
    connect(adminView->backButton, &QPushButton::clicked, this, [this]()
            { pages->setCurrentIndex(1); });
}

void MainWindow::login()
{
    role = loginView->checkLogin();
    if (role == "")
        return;
    showHome();

    if (role == "Customer" && !promotionShown)
    {
        PromotionDialog dialog(this, samplePromotion());
        dialog.exec();
        promotionShown = true;
    }
}

void MainWindow::logout()
{
    role = "";
    loginView->clear();
    pages->setCurrentIndex(0);
}

void MainWindow::showHome()
{
    welcomeLabel->setText("Logged in as " + role);
    searchButton->setVisible(role == "Customer" || role == "Agent");
    myReservationsButton->setVisible(role == "Customer");
    customersButton->setVisible(role == "Agent");
    reservationsButton->setVisible(role == "Agent");
    flightsButton->setVisible(role == "Admin");
    pages->setCurrentIndex(1);
}

void MainWindow::openBooking()
{
    Flight *f = flightSearchView->selectedFlight();
    if (f == nullptr)
        return;
    bookingView->setFlight(*f);
    pages->setCurrentIndex(3);
}

void MainWindow::openPayment()
{
    paymentView->setReservation(bookingView->reservationID, bookingView->price);
    pages->setCurrentIndex(4);
}

void MainWindow::openCustomers()
{
    customerView->showFor(role);
    pages->setCurrentIndex(5);
}