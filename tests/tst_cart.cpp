#include "models/Cart.h"
#include "models/Money.h"

#include <QtTest>

class TestCart : public QObject
{
    Q_OBJECT
    static Product make(int id, const QString &name, double price, int stock)
    {
        Product p;
        p.id = id;
        p.name = name;
        p.barcode = QString::number(1000 + id);
        p.priceCents = Money::fromDouble(price);
        p.stock = stock;
        return p;
    }

private slots:
    void addAndMerge()
    {
        Cart cart;
        const Product milk = make(1, "Milk", 38.00, 10);
        QCOMPARE(cart.addProduct(milk, 2), Cart::AddResult::Ok);
        QCOMPARE(cart.addProduct(milk, 1), Cart::AddResult::Ok);   // same product -> same line
        QCOMPARE(cart.rowCount(), 1);
        QCOMPARE(cart.itemCount(), 3);
        QCOMPARE(cart.subtotalCents(), qint64(11400));
    }

    void stockLimit()
    {
        Cart cart;
        const Product p = make(1, "Chocolate", 15.0, 3);
        QCOMPARE(cart.addProduct(p, 3), Cart::AddResult::Ok);
        QCOMPARE(cart.addProduct(p, 1), Cart::AddResult::NotEnoughStock);
        QCOMPARE(cart.itemCount(), 3);
        QCOMPARE(cart.addProduct(make(2, "Out", 5.0, 0)), Cart::AddResult::NotEnoughStock);
        QCOMPARE(cart.addProduct(Product()), Cart::AddResult::Invalid);
    }

    void totalsWithDiscountAndTax()
    {
        Cart cart;
        cart.addProduct(make(1, "A", 100.00, 10), 1);
        cart.addProduct(make(2, "B", 50.00, 10), 2);   // subtotal 200.00
        cart.setDiscountPercent(10);                   // -20.00 -> 180.00
        QCOMPARE(cart.discountCents(), qint64(2000));
        QCOMPARE(cart.taxCents(), qint64(2520));       // 14% of 180.00
        QCOMPARE(cart.totalCents(), qint64(20520));
    }

    void lineDiscountsComeBeforeTax()
    {
        Cart cart;
        cart.addProduct(make(1, "A", 100.00, 10), 2);   // 200.00
        QVERIFY(cart.setLineDiscount(0, 5000));         // -50.00 on this line -> 150.00
        QCOMPARE(cart.lineDiscountsCents(), qint64(5000));
        QCOMPARE(cart.discountCents(), qint64(5000));
        QCOMPARE(cart.taxCents(), qint64(2100));        // 14% of 150.00
        QCOMPARE(cart.totalCents(), qint64(17100));
        QVERIFY(cart.setLineDiscount(0, 99999999));     // clamped to the line's value
        QCOMPARE(cart.discountCents(), qint64(20000));
        QCOMPARE(cart.totalCents(), qint64(0));
        QVERIFY(!cart.setLineDiscount(3, 100));         // no such line
    }

    void lineDiscountStacksWithCartPercent()
    {
        Cart cart;
        cart.addProduct(make(1, "A", 100.00, 10), 2);   // 200.00
        cart.setLineDiscount(0, 5000);                  // 150.00 left
        cart.setDiscountPercent(10);                    // 10% of 150.00 = 15.00
        QCOMPARE(cart.discountCents(), qint64(6500));
    }

    void roundingIsToNearestCent()
    {
        Cart cart;
        cart.addProduct(make(1, "Odd", 0.99, 10), 1);  // 99 cents, 14% = 13.86 -> 14
        QCOMPARE(cart.taxCents(), qint64(14));
        QCOMPARE(cart.totalCents(), qint64(113));
    }

    void percentsAreClamped()
    {
        Cart cart;
        cart.setDiscountPercent(250);
        QCOMPARE(cart.discountPercent(), 100);
        cart.setDiscountPercent(-5);
        QCOMPARE(cart.discountPercent(), 0);
    }

    void changeQuantityAndRemove()
    {
        Cart cart;
        cart.addProduct(make(1, "A", 10.0, 5), 1);
        QVERIFY(cart.setQuantity(0, 4));
        QCOMPARE(cart.itemCount(), 4);
        QVERIFY(!cart.setQuantity(0, 6));              // above stock
        QVERIFY(!cart.setQuantity(0, 0));              // below one
        cart.removeLine(0);
        QVERIFY(cart.isEmpty());
        QCOMPARE(cart.totalCents(), qint64(0));
    }

    void emitsTotalsChanged()
    {
        Cart cart;
        QSignalSpy spy(&cart, &Cart::totalsChanged);
        cart.addProduct(make(1, "A", 10.0, 5), 1);
        cart.clear();
        QCOMPARE(spy.count(), 2);
    }

    void moneyFormatting()
    {
        QCOMPARE(Money::format(3850), QString("38.50 EGP"));
        QCOMPARE(Money::format(5), QString("0.05 EGP"));
        QCOMPARE(Money::format(-1250), QString("-12.50 EGP"));
    }
};

QTEST_APPLESS_MAIN(TestCart)
#include "tst_cart.moc"
