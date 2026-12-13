#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "db/Database.h"
#include <QMainWindow>

class CheckoutPage;
class InventoryPage;
class ReportsPage;
class QTabWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(Database &db, const Database::User &user, QWidget *parent = nullptr);
    bool loggedOut() const { return m_loggedOut; }   // true when the user chose File > Log out

private:
    Database &m_db;
    Database::User m_user;
    bool m_loggedOut = false;
    QTabWidget *m_tabs;
    CheckoutPage *m_checkout;
    InventoryPage *m_inventory = nullptr;   // managers only
    ReportsPage *m_reports = nullptr;       // managers only
};

#endif // MAINWINDOW_H
