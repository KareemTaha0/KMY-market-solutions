#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include "db/Database.h"
#include <QDialog>

class QLabel;
class QLineEdit;

class LoginDialog : public QDialog
{
    Q_OBJECT
public:
    explicit LoginDialog(Database &db, QWidget *parent = nullptr);
    Database::User user() const { return m_user; }

public slots:
    void accept() override;     // checks the password before closing

private:
    Database &m_db;
    Database::User m_user;
    QLineEdit *m_username;
    QLineEdit *m_password;
    QLabel *m_error;
};

#endif // LOGINDIALOG_H
