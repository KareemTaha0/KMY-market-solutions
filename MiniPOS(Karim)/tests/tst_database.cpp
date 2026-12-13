#include "db/Database.h"
#include "models/Money.h"
#include "models/Receipt.h"

#include <QtTest>

class TestDatabase : public QObject
{
    Q_OBJECT
private slots:
    void seedAndLogin()
    {
        Database db;
        QVERIFY(db.open(":memory:"));
        QVERIFY(db.allProducts().size() >= 10);
        QVERIFY(db.authenticate("manager", "manager123").isManager());
        QVERIFY(!db.authenticate("cashier", "cashier123").isManager());
        QVERIFY(!db.authenticate("manager", "wrong").isValid());
        QVERIFY(!db.authenticate("nobody", "x").isValid());
    }

    void productCrud()
    {
        Database db;
        QVERIFY(db.open(":memory:"));
        Product p;
        p.barcode = "999";
        p.name = "Test item";
        p.priceCents = 1234;
        p.stock = 7;
        QVERIFY(db.addProduct(p));
        QVERIFY(p.id > 0);

        Product dup = p;
        dup.id = 0;
        QString err;
        QVERIFY(!db.addProduct(dup, &err));            // barcode must be unique
        QVERIFY(!err.isEmpty());

        p.name = "Renamed";
        QVERIFY(db.updateProduct(p));
        QCOMPARE(db.productByBarcode("999").name, QString("Renamed"));
        QCOMPARE(db.allProducts("renam").size(), 1);

        QVERIFY(db.deleteProduct(p.id));
        QVERIFY(!db.productByBarcode("999").isValid());
    }

    void saleReducesStockAndBuildsReceipt()
    {
        Database db;
        QVERIFY(db.open(":memory:"));
        const Database::User cashier = db.authenticate("cashier", "cashier123");
        Product milk = db.productByBarcode("6221000000011");
        const int before = milk.stock;

        Cart cart;
        cart.addProduct(milk, 3);
        QString err;
        QCOMPARE(db.recordSale(cart, cashier.id, cart.totalCents() - 1, "Cash", &err), -1);  // underpaid
        QCOMPARE(db.productById(milk.id).stock, before);                                      // nothing changed

        const int id = db.recordSale(cart, cashier.id, 20000, "Cash", &err);
        QVERIFY2(id > 0, qPrintable(err));
        QCOMPARE(db.productById(milk.id).stock, before - 3);

        const SaleDetail d = db.saleDetail(id);
        QCOMPARE(d.lines.size(), 1);
        QCOMPARE(d.totalCents, cart.totalCents());
        QCOMPARE(d.cashier, QString("cashier"));
        QVERIFY(Receipt::format(d).contains("TOTAL"));

        const DailySummary s = db.summary(QDate::currentDate(), QDate::currentDate());
        QCOMPARE(s.salesCount, 1);
        QCOMPARE(s.itemsSold, 3);
        QCOMPARE(s.revenueCents, cart.totalCents());
        QCOMPARE(db.topSellers(QDate::currentDate(), QDate::currentDate()).first().quantity, 3);
        QCOMPARE(db.sales(QDate::currentDate(), QDate::currentDate()).size(), 1);
    }

    void cannotOversell()
    {
        Database db;
        QVERIFY(db.open(":memory:"));
        Product choc = db.productByBarcode("6221000000127");   // stock 4
        Cart cart;
        QCOMPARE(cart.addProduct(choc, 4), Cart::AddResult::Ok);
        // Someone else buys 2 units before this cart is paid:
        QVERIFY(db.adjustStock(choc.id, -2));
        QString err;
        QCOMPARE(db.recordSale(cart, 1, 100000, "Cash", &err), -1);
        QVERIFY(err.contains("Not enough stock"));
        QCOMPARE(db.productById(choc.id).stock, 2);            // rolled back
        QCOMPARE(db.summary(QDate::currentDate(), QDate::currentDate()).salesCount, 0);
    }
};

QTEST_APPLESS_MAIN(TestDatabase)
#include "tst_database.moc"
