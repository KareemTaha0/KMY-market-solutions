#include "ui/PaymentDialog.h"
#include "models/Money.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <cmath>

PaymentDialog::PaymentDialog(qint64 totalCents, QWidget *parent) : QDialog(parent), m_total(totalCents)
{
    setWindowTitle(tr("Payment"));

    auto *due = new QLabel(Money::format(m_total));
    due->setStyleSheet("font-size: 26px; font-weight: bold;");

    m_method = new QComboBox;
    m_method->addItems({tr("Cash"), tr("Card")});   // card is simulated

    m_tendered = new QDoubleSpinBox;
    m_tendered->setDecimals(2);
    m_tendered->setRange(0, 10000000);
    m_tendered->setSuffix(" EGP");
    m_tendered->setValue(std::ceil(Money::toDouble(m_total)));
    m_tendered->selectAll();

    m_change = new QLabel;
    m_change->setStyleSheet("font-size: 18px;");

    // Quick-cash buttons
    auto *quick = new QHBoxLayout;
    auto *exact = new QPushButton(tr("Exact"));
    connect(exact, &QPushButton::clicked, this, [this] { m_tendered->setValue(Money::toDouble(m_total)); });
    quick->addWidget(exact);
    for (int note : {50, 100, 200}) {
        auto *b = new QPushButton(QString::number(note));
        connect(b, &QPushButton::clicked, this, [this, note] { m_tendered->setValue(note); });
        quick->addWidget(b);
    }

    auto *form = new QFormLayout;
    form->addRow(tr("Total due"), due);
    form->addRow(tr("Method"), m_method);
    form->addRow(tr("Amount paid"), m_tendered);
    form->addRow(QString(), quick);
    form->addRow(tr("Change"), m_change);

    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    m_ok = buttons->button(QDialogButtonBox::Ok);
    m_ok->setText(tr("Complete sale"));
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    auto *layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(buttons);

    connect(m_method, &QComboBox::currentIndexChanged, this, &PaymentDialog::refresh);
    connect(m_tendered, &QDoubleSpinBox::valueChanged, this, &PaymentDialog::refresh);
    refresh();
}

qint64 PaymentDialog::tenderedCents() const
{
    return m_method->currentIndex() == 1 ? m_total : Money::fromDouble(m_tendered->value());
}

QString PaymentDialog::method() const
{
    return m_method->currentIndex() == 1 ? QStringLiteral("Card") : QStringLiteral("Cash");
}

void PaymentDialog::refresh()
{
    const bool card = m_method->currentIndex() == 1;
    m_tendered->setEnabled(!card);
    const qint64 change = tenderedCents() - m_total;
    m_change->setText(change >= 0 ? Money::format(change) : tr("Not enough"));
    m_ok->setEnabled(change >= 0);
}
