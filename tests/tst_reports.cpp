#include "db/Database.h"
#include "models/Cart.h"
#include "reports/ReportsLogic.h"

#include <QtTest>

// ReportsLogic is pure maths on records; the second half checks that the database feeds it correctly.
class TestReports : public QObject
{
    Q_OBJECT
private slots:
    void salesReportTotalsAndGrouping()
    {
        Reports::ReportsLogic logic;
        logic.setSalesData({
            {"1", QDate(2026, 12, 1), QTime(10, 0), "cashier", 3, 100.0},
            {"2", QDate(2026, 12, 1), QTime(11, 0), "cashier", 1, 50.0},
            {"3", QDate(2026, 12, 3), QTime(9, 0), "manager", 2, 30.0},
            {"4", QDate(2026, 12, 20), QTime(9, 0), "manager", 2, 999.0},   // outside the range
        });
        const auto report = logic.salesReport(QDate(2026, 12, 1), QDate(2026, 12, 7), "Day");
        QCOMPARE(report.orderCount, 3);
        QCOMPARE(report.totalSales, 180.0);
        QCOMPARE(report.averageBasket, 60.0);
        QCOMPARE(report.trend.size(), 7);                       // one point per day, empty days included
        QCOMPARE(report.recentSales.first().receipt, QString("3"));   // newest first
    }

    void bestSellersRankByUnitsOrRevenue()
    {
        Reports::ReportsLogic logic;
        const QDate d(2026, 12, 1);
        logic.setProductSalesData({{"Milk", "Dairy", d, 10, 380.0},
                                   {"Rice", "Grocery", d, 4, 146.0},
                                   {"Cheese", "Dairy", d, 2, 130.0}});
        auto byUnits = logic.bestSellers(d, d, false);
        QCOMPARE(byUnits.topProduct, QString("Milk"));
        QCOMPARE(byUnits.topCategory, QString("Dairy"));
        QCOMPARE(byUnits.totalUnitsSold, 16);
        auto byRevenue = logic.bestSellers(d, d, true);
        QCOMPARE(byRevenue.products.first().name, QString("Milk"));
        QCOMPARE(byRevenue.products.last().name, QString("Cheese"));
    }

    void databaseFeedsReports()
    {
        Database db;
        QVERIFY(db.open(":memory:"));
        const auto manager = db.authenticate("manager", "manager123");

        Product milk = db.productByBarcode("6221000000011");        // 38.00, Dairy
        QCOMPARE(milk.category, QString("Dairy"));
        Cart cart;
        cart.addProduct(milk, 2);                                   // 76.00
        QVERIFY(cart.setLineDiscount(0, 1000));                     // -10.00 on the line
        QString err;
        const int id = db.recordSale(cart, manager.id, cart.totalCents(), "Cash", &err);
        QVERIFY2(id > 0, qPrintable(err));

        const QDate today = QDate::currentDate();
        const auto sales = db.saleReportRows(today, today);
        QCOMPARE(sales.size(), 1);
        QCOMPARE(sales.first().itemCount, 2);
        QCOMPARE(sales.first().totalCents, cart.totalCents());
        QCOMPARE(sales.first().cashier, QString("manager"));

        const auto products = db.productSalesRows(today, today);
        QCOMPARE(products.size(), 1);
        QCOMPARE(products.first().category, QString("Dairy"));
        QCOMPARE(products.first().units, 2);
        QCOMPARE(products.first().revenueCents, qint64(6600));      // 76.00 - 10.00, before VAT
    }

    void queueSimulationIsBounded()
    {
        Reports::ReportsLogic logic;
        const auto result = logic.simulateQueues(3, 30, 4);
        QCOMPARE(result.lanes.size(), 3);
        int customers = 0;
        for (const auto &lane : result.lanes)
            customers += lane.customers;
        QCOMPARE(customers, 30);
    }
};

QTEST_APPLESS_MAIN(TestReports)
#include "tst_reports.moc"
