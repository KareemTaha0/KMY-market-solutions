#ifndef REPORTSPAGE_H
#define REPORTSPAGE_H

#include "db/Database.h"
#include <QWidget>

class QDateEdit;
class QLabel;
class QTableWidget;

class ReportsPage : public QWidget
{
    Q_OBJECT
public:
    explicit ReportsPage(Database &db, QWidget *parent = nullptr);

public slots:
    void refresh();

private slots:
    void onOpenReceipt();
    void onExportCsv();

private:
    Database &m_db;
    QDateEdit *m_from;
    QDateEdit *m_to;
    QLabel *m_sales;
    QLabel *m_items;
    QLabel *m_revenue;
    QLabel *m_tax;
    QLabel *m_average;
    QTableWidget *m_top;
    QTableWidget *m_history;
};

#endif // REPORTSPAGE_H
