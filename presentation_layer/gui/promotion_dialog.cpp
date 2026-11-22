#include "promotion_dialog.h"
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

PromotionDialog::PromotionDialog(QWidget *parent, QString promotion) : QDialog(parent)
{
    setWindowTitle("Monthly Promotion");
    QLabel *title = new QLabel("This month's promotion:");
    QLabel *text = new QLabel(promotion);
    QPushButton *okButton = new QPushButton("OK");

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(title);
    layout->addWidget(text);
    layout->addWidget(okButton);

    connect(okButton, &QPushButton::clicked, this, &QDialog::accept);
}