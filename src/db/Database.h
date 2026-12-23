#ifndef DATABASE_H
#define DATABASE_H

#include "models/Cart.h"
#include "models/Product.h"
#include "models/Sale.h"

#include <QDate>
#include <QSqlDatabase>
#include <QString>
#include <QVector>

// Everything that touches SQLite lives here, so the UI never writes SQL.
class Database
{
public:
    enum class Role { Cashier, Manager };

    struct User
    {
        int id = 0;
        QString username;
        Role role = Role::Cashier;
        bool isValid() const { return id > 0; }
        bool isManager() const { return role == Role::Manager; }
    };

    Database() = default;
    ~Database();
    Database(const Database &) = delete;
    Database &operator=(const Database &) = delete;

    // path may be ":memory:" (used by the unit tests)
    bool open(const QString &path, QString *error = nullptr);

    // Users
    User authenticate(const QString &username, const QString &password);
    bool addUser(const QString &username, const QString &password, Role role, QString *error = nullptr);

    // Products
    QVector<Product> allProducts(const QString &filter = QString());
    Product productByBarcode(const QString &barcode);
    Product productById(int id);
    bool addProduct(Product &product, QString *error = nullptr);   // sets product.id
    bool updateProduct(const Product &product, QString *error = nullptr);
    bool deleteProduct(int id, QString *error = nullptr);
    bool adjustStock(int id, int delta, QString *error = nullptr);

    // Sales: returns the new sale id, or -1 on failure (nothing is saved then)
    int recordSale(const Cart &cart, int cashierId, qint64 tenderedCents,
                   const QString &method, QString *error = nullptr);
    SaleDetail saleDetail(int saleId);

    // Reports
    DailySummary summary(const QDate &from, const QDate &to);
    QVector<TopSeller> topSellers(const QDate &from, const QDate &to, int limit = 10);
    QVector<SaleRow> sales(const QDate &from, const QDate &to, int limit = 500);

    // Feeds for the Reports tab (see ReportsPage): every sale in range, and units/net revenue
    // per product per day. Both use the product's category as it is now.
    QVector<SaleReportRow> saleReportRows(const QDate &from, const QDate &to);
    QVector<ProductSalesRow> productSalesRows(const QDate &from, const QDate &to);

private:
    bool createSchema(QString *error);
    bool ensureColumn(const QString &table, const QString &column, const QString &definition, QString *error);
    bool seedIfEmpty(QString *error);
    static QString hashPassword(const QString &salt, const QString &password);

    QSqlDatabase m_db;
    QString m_connection;
};

#endif // DATABASE_H
