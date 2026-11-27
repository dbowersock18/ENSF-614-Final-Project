#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QLabel>
#include <QPushButton>

#include "login_view.h"
#include "flight_search_view.h"
#include "booking_view.h"
#include "payment_view.h"
#include "customer_view.h"
#include "admin_view.h"
#include "promotion_dialog.h"
#include "business_logic_layer.h"


class MainWindow : public QMainWindow
{
public:
    MainWindow();

private:
    Business business;

    QString role;

    // ID of the currently logged-in customer.
    // -1 means no customer is currently logged in.
    int currentCustomerID;

    bool promotionShown;


    QStackedWidget *pages;

    LoginView *loginView;

    FlightSearchView *flightSearchView;

    BookingView *bookingView;

    PaymentView *paymentView;

    CustomerView *customerView;

    AdminView *adminView;


    QLabel *welcomeLabel;

    QPushButton *searchButton;

    QPushButton *myReservationsButton;

    QPushButton *customersButton;

    QPushButton *reservationsButton;

    QPushButton *flightsButton;


    void login();

    void logout();

    void showHome();

    void openBooking();

    void openPayment();

    void openCustomers();
};


#endif