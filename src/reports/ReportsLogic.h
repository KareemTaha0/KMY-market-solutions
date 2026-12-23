#ifndef REPORTSLOGIC_H
#define REPORTSLOGIC_H

#include <QDate>
#include <QTime>
#include <QString>
#include <QVector>

namespace Reports {

struct SaleRecord
{
    QString receipt;
    QDate date;
    QTime time;
    QString cashier;
    int itemCount = 0;
    double total = 0.0;
};

struct SalesPoint
{
    QString label;
    double amount = 0.0;
};

struct SalesReport
{
    QVector<SaleRecord> allSales;
    QVector<SaleRecord> recentSales;
    QVector<SalesPoint> trend;
    double totalSales = 0.0;
    int orderCount = 0;
    double averageBasket = 0.0;
};

struct RankedProduct
{
    QString name;
    QString category;
    int unitsSold = 0;
    double revenue = 0.0;
};

struct BestSellerReport
{
    QVector<RankedProduct> products;
    int totalUnitsSold = 0;
    int distinctProducts = 0;
    QString topProduct;
    QString topCategory;
    double topCategoryRevenue = 0.0;
};

struct LaneStatus
{
    int laneNumber = 0;
    int customers = 0;
    double averageWaitMinutes = 0.0;
    int loadPercent = 0;
};

struct LaneSimulationResult
{
    QVector<LaneStatus> lanes;
    int totalCustomers = 0;
    double averageWaitMinutes = 0.0;
};

struct ProductSaleRecord
{
    QString name;
    QString category;
    QDate date;
    int units = 0;
    double revenue = 0.0;
};

class ReportsLogic
{
public:
    ReportsLogic();

    SalesReport salesReport(const QDate &from, const QDate &to,
                            const QString &groupBy) const;
    BestSellerReport bestSellers(const QDate &from, const QDate &to,
                                 bool rankByRevenue) const;
    LaneSimulationResult simulateQueues(int laneCount, int customerCount,
                                        int serviceMinutes) const;

    // Data is supplied by the integration layer; ReportsLogic owns no database connection.
    void setSalesData(const QVector<SaleRecord> &sales);
    void setProductSalesData(const QVector<ProductSaleRecord> &productSales);

private:
    QVector<SaleRecord> sales_;
    QVector<ProductSaleRecord> productEntries_;
};

} // namespace Reports

#endif // REPORTSLOGIC_H
