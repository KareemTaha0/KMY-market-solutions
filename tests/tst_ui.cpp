#include "db/Database.h"
#include "ui/CheckoutPage.h"
#include "ui/InventoryPage.h"
#include "ui/MainWindow.h"
#include "ui/ReportsPage.h"

#include <QApplication>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QLabel>
#include <QPixmap>
#include <QDir>
#include <QGroupBox>
#include <QLineEdit>
#include <QPushButton>
#include <QRadioButton>
#include <QSpinBox>
#include <QStackedWidget>
#include <QTabWidget>
#include <QTableWidget>
#include <QTimer>
#include <QtTest>

// Drives the real merged window (offscreen): scan -> discount -> pay -> receipt -> other tabs update.
class TestUi : public QObject
{
    Q_OBJECT

    static void closeModalsSoon()
    {
        auto *t = new QTimer(qApp);
        t->setInterval(20);
        QObject::connect(t, &QTimer::timeout, [t] {
            if (QWidget *w = QApplication::activeModalWidget())
                w->close();
        });
        t->start();
    }

private slots:
    void initTestCase() { closeModalsSoon(); }

    void resourcesLoad()
    {
        for (const char *path : {":/icon.png", ":/logo.png", ":/plus.png", ":/minus.png",
                                 ":/icons/kmy-logo.png", ":/icons/arrow-down.xpm"})
            QVERIFY2(!QPixmap(path).isNull(), path);
    }

    void managerFullSale()
    {
        Database db;
        QVERIFY(db.open(":memory:"));
        MainWindow win(db, db.authenticate("manager", "manager123"));
        win.show();
        QTabWidget *tabs = win.findChild<QTabWidget *>();
        QCOMPARE(tabs->count(), 3);

        auto *co = win.findChild<CheckoutPage *>();
        auto *edit = co->findChild<QLineEdit *>("barcodeEdit");
        auto *table = co->findChild<QTableWidget *>("cartTable");
        auto *stack = co->findChild<QStackedWidget *>("stackedWidget");

        // scan by barcode, then by name
        edit->setText("6221000000011");
        co->findChild<QPushButton *>("addButton")->click();
        QCOMPARE(table->rowCount(), 1);
        edit->setText("6221000000011");
        QTest::keyClick(edit, Qt::Key_Return);
        QCOMPARE(table->item(0, 4)->text(), QString("2"));
        edit->setText("nosuchthing");
        co->findChild<QPushButton *>("addButton")->click();
        QVERIFY(co->findChild<QLabel *>("statusLabel")->text().contains("No product"));

        // fixed 10.00 discount on the selected line
        table->selectRow(0);
        co->findChild<QComboBox *>("discountTypeCombo")->setCurrentIndex(2);
        co->findChild<QDoubleSpinBox *>("discountValueSpin")->setValue(10.0);
        co->findChild<QPushButton *>("applyDiscountButton")->click();
        QCOMPARE(table->item(0, 5)->text(), QString("10.00"));
        QCOMPARE(table->item(0, 6)->text(), QString("66.00"));      // 76 - 10

        // pay: 66.00 + 14% = 75.24
        co->findChild<QPushButton *>("payButton")->click();
        QCOMPARE(stack->currentIndex(), 1);
        QVERIFY(!co->findChild<QPushButton *>("confirmPaymentButton")->isEnabled());
        co->findChild<QPushButton *>("cash100Button")->click();
        QCOMPARE(co->findChild<QLabel *>("changeValueLabel")->text(), QString("24.76 EGP"));
        co->findChild<QPushButton *>("confirmPaymentButton")->click();   // receipt dialog auto-closed

        QCOMPARE(stack->currentIndex(), 0);
        QCOMPARE(table->rowCount(), 0);
        QCOMPARE(db.productByBarcode("6221000000011").stock, 58);
        QVERIFY(co->findChild<QPushButton *>("receiptButton")->isEnabled());

        // Reports tab picked the sale up
        auto *rp = win.findChild<ReportsPage *>();
        tabs->setCurrentWidget(rp);
        auto *sales = rp->findChild<QTableWidget *>("salesTable");
        QCOMPARE(sales->rowCount(), 1);
        QCOMPARE(sales->item(0, 3)->text(), QString("2"));
        QCOMPARE(sales->item(0, 4)->text(), QString("75.24"));
        QCOMPARE(rp->findChild<QTableWidget *>("bestTable")->item(0, 2)->text(), QString("Dairy"));

        // screenshots for a visual check
        const QString dir = qEnvironmentVariable("KMY_SHOTS");
        if (!dir.isEmpty()) {
            QDir().mkpath(dir);
            win.resize(1200, 780);
            for (int i = 0; i < tabs->count(); ++i) {
                tabs->setCurrentIndex(i);
                QApplication::processEvents();
                win.grab().save(QString("%1/tab%2.png").arg(dir).arg(i));
            }
        }
    }

    void cashierHasNoDiscountsOrExtraTabs()
    {
        Database db;
        QVERIFY(db.open(":memory:"));
        MainWindow win(db, db.authenticate("cashier", "cashier123"));
        QCOMPARE(win.findChild<QTabWidget *>()->count(), 1);
        auto *co = win.findChild<CheckoutPage *>();
        QVERIFY(!co->findChild<QGroupBox *>("discountGroup")->isEnabled());
    }

    void stockLimitBlocksOverSelling()
    {
        Database db;
        QVERIFY(db.open(":memory:"));
        MainWindow win(db, db.authenticate("manager", "manager123"));
        auto *co = win.findChild<CheckoutPage *>();
        co->findChild<QLineEdit *>("barcodeEdit")->setText("6221000000127");   // stock 4
        co->findChild<QSpinBox *>("quantitySpin")->setValue(5);
        co->findChild<QPushButton *>("addButton")->click();
        QCOMPARE(co->findChild<QTableWidget *>("cartTable")->rowCount(), 0);
        QVERIFY(co->findChild<QLabel *>("statusLabel")->text().contains("Not enough stock"));
    }
};

QTEST_MAIN(TestUi)
#include "tst_ui.moc"
