#include "ui/LoginDialog.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

LoginDialog::LoginDialog(Database &db, QWidget *parent) : QDialog(parent), m_db(db)
{
    setWindowTitle(tr("K Market Yalla - Log in"));
    setModal(true);

    auto *title = new QLabel(tr("<h2>K Market Yalla</h2>Supermarket Checkout System"));
    m_username = new QLineEdit;
    m_password = new QLineEdit;
    m_password->setEchoMode(QLineEdit::Password);
    m_error = new QLabel;
    m_error->setStyleSheet("color: #c0392b;");
    auto *hint = new QLabel(tr("<small>Demo accounts: <b>manager / manager123</b> and "
                               "<b>cashier / cashier123</b></small>"));

    auto *form = new QFormLayout;
    form->addRow(tr("Username"), m_username);
    form->addRow(tr("Password"), m_password);

    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    buttons->button(QDialogButtonBox::Ok)->setText(tr("Log in"));
    buttons->button(QDialogButtonBox::Cancel)->setText(tr("Exit"));
    connect(buttons, &QDialogButtonBox::accepted, this, &LoginDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    auto *layout = new QVBoxLayout(this);
    layout->addWidget(title);
    layout->addLayout(form);
    layout->addWidget(m_error);
    layout->addWidget(hint);
    layout->addWidget(buttons);
    setMinimumWidth(340);
}

void LoginDialog::accept()
{
    m_user = m_db.authenticate(m_username->text(), m_password->text());
    if (!m_user.isValid()) {
        m_error->setText(tr("Wrong username or password."));
        m_password->clear();
        m_password->setFocus();
        return;
    }
    QDialog::accept();
}
