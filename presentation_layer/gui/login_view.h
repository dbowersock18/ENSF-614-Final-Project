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
    void clear();

    QPushButton *loginButton;

private:
    QLineEdit *usernameBox;
    QLineEdit *passwordBox;
};

#endif