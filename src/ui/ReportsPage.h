#ifndef REPORTSPAGE_H
#define REPORTSPAGE_H

#include "db/Database.h"
#include "reports/ReportsLogic.h"

#include <QVector>
#include <QWidget>
#include <functional>
#include <memory>

class QPaintEvent;

class SalesTrendChart : public QWidget
{
public:
    explicit SalesTrendChart(QWidget *parent = nullptr);
    void setPoints(const QVector<Reports::SalesPoint> &points);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QVector<Reports::SalesPoint> points;
};

QT_BEGIN_NAMESPACE
namespace Ui {
class ReportsPage;
}
QT_END_NAMESPACE

// The Reports tab: sales report, best sellers and a checkout-queue simulation.
// ReportsLogic stays free of SQL; this page loads rows from the Database and hands them over.
class ReportsPage : public QWidget
{
    Q_OBJECT

public:
    explicit ReportsPage(Database &db, QWidget *parent = nullptr);
    ~ReportsPage() override;

public slots:
    void refresh();         // reload from the database and redraw both reports

private:
    void loadFromDatabase();

    Database &m_db;
    Ui::ReportsPage *ui;
    std::unique_ptr<Reports::ReportsLogic> reportsLogic;
    std::function<void()> refreshSalesReport;
    std::function<void()> refreshBestSellersReport;
};

#endif // REPORTSPAGE_H
