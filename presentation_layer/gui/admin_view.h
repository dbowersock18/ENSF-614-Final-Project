#ifndef ADMIN_VIEW_H
#define ADMIN_VIEW_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include "business_logic_layer.h"

class AdminView : public QWidget
{
public:
    AdminView(Business &business);

    QPushButton *backButton;

private:
    Business &business;
    QLineEdit *idBox;
    QLineEdit *airlineBox;
    QLineEdit *originBox;
    QLineEdit *destinationBox;
    QLineEdit *dateBox;
    QLineEdit *priceBox;
    QLineEdit *seatsBox;

    void addFlight();
    void removeFlight();
};

#endif