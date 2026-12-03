#include "login_view.h"

#include <QFormLayout>
#include <QMessageBox>


LoginView::LoginView()
{
    QFormLayout *form =
        new QFormLayout(this);

    usernameBox =
        new QLineEdit;

    passwordBox =
        new QLineEdit;

    passwordBox->setEchoMode(
        QLineEdit::Password
    );

    loginButton =
        new QPushButton("Login");

    form->addRow(
        "Username:",
        usernameBox
    );

    form->addRow(
        "Password:",
        passwordBox
    );

    form->addRow(
        loginButton
    );


    // No customer logged in initially
    customerID = -1;
}


// -----------------------------------------------------------------------------
// CHECK LOGIN
// Returns the user's role.
// -----------------------------------------------------------------------------

QString LoginView::checkLogin()
{
    QString user =
        usernameBox->text();

    QString pass =
        passwordBox->text();


    // -------------------------------------------------------------------------
    // TEST ACCOUNTS
    //
    // Customer account is linked to customer ID 1.
    // Agent and Admin are not customer accounts.
    // -------------------------------------------------------------------------

    if (
        user == "customer" &&
        pass == "customer"
    )
    {
        customerID = 1;

        return "Customer";
    }


    if (
        user == "agent" &&
        pass == "agent"
    )
    {
        customerID = -1;

        return "Agent";
    }


    if (
        user == "admin" &&
        pass == "admin"
    )
    {
        customerID = -1;

        return "Admin";
    }


    // Invalid login
    customerID = -1;


    QMessageBox::warning(
        this,
        "Login Failed",
        "Invalid username or password."
    );


    return "";
}


// -----------------------------------------------------------------------------
// GET CUSTOMER ID
// -----------------------------------------------------------------------------

int LoginView::getCustomerID() const
{
    return customerID;
}


// -----------------------------------------------------------------------------
// CLEAR LOGIN
// -----------------------------------------------------------------------------

void LoginView::clear()
{
    usernameBox->clear();

    passwordBox->clear();

    customerID = -1;
}
