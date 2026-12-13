#ifndef WIDGET_H
#define WIDGET_H

#include "reportslogic.h"

#include <QVector>
#include <QWidget>
#include <functional>
#include <memory>

namespace Reports {
class ReportsLogic;
}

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
class Widget;
}
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    explicit Widget(QWidget *parent = nullptr);
    ~Widget() override;

    // Integration can pass records here without coupling ReportsLogic to SQL.
    void setReportData(const QVector<Reports::SaleRecord> &sales,
                       const QVector<Reports::ProductSaleRecord> &productSales);

private:
    Ui::Widget *ui;
    std::unique_ptr<Reports::ReportsLogic> reportsLogic;
    std::function<void()> refreshSalesReport;
    std::function<void()> refreshBestSellersReport;
};
#endif // WIDGET_H
