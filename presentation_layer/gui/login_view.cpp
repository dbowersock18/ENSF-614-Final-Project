#include "login_view.h"
#include <QFormLayout>
#include <QMessageBox>

LoginView::LoginView()
{
    QFormLayout *form = new QFormLayout(this);
    usernameBox = new QLineEdit;
    passwordBox = new QLineEdit;
    passwordBox->setEchoMode(QLineEdit::Password);
    loginButton = new QPushButton("Login");
    form->addRow("Username:", usernameBox);
    form->addRow("Password:", passwordBox);
    form->addRow(loginButton);
}

// returns the role of the user, or "" if the login is wrong
QString LoginView::checkLogin()
{
    QString user = usernameBox->text();
    QString pass = passwordBox->text();

    // test accounts for now
    if (user == "customer" && pass == "customer")
        return "Customer";
    if (user == "agent" && pass == "agent")
        return "Agent";
    if (user == "admin" && pass == "admin")
        return "Admin";

    QMessageBox::warning(this, "Login Failed", "Invalid username or password.");
    return "";
}

void LoginView::clear()
{
    usernameBox->clear();
    passwordBox->clear();
}