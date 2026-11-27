#ifndef LOGIN_VIEW_H
#define LOGIN_VIEW_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>

class LoginView : public QWidget
{
public:
    LoginView();

    QString checkLogin();

    // Returns the customer ID associated with the logged-in account.
    // Returns -1 if the account is not a customer.
    int getCustomerID() const;

    void clear();

    QPushButton *loginButton;

private:
    QLineEdit *usernameBox;
    QLineEdit *passwordBox;

    int customerID;
};

#endif