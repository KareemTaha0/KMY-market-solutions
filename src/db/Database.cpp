#include "db/Database.h"
#include "models/Money.h"

#include <QCryptographicHash>
#include <QRandomGenerator>
#include <QSqlError>
#include <QSqlQuery>
#include <QUuid>

namespace {

void setError(QString *error, const QString &text)
{
    if (error)
        *error = text;
}

const char *kProductColumns = "id, barcode, name, price_cents, stock, low_stock_threshold, category";

Product productFromQuery(const QSqlQuery &q)
{
    Product p;
    p.id = q.value(0).toInt();
    p.barcode = q.value(1).toString();
    p.name = q.value(2).toString();
    p.priceCents = q.value(3).toLongLong();
    p.stock = q.value(4).toInt();
    p.lowStockThreshold = q.value(5).toInt();
    p.category = q.value(6).toString();
    return p;
}

QString friendlySqlError(const QSqlError &e)
{
    if (e.text().contains(QLatin1String("UNIQUE"), Qt::CaseInsensitive))
        return QObject::tr("A record with the same unique value (e.g. barcode or username) already exists.");
    return e.text();
}

} // namespace

Database::~Database()
{
    if (!m_connection.isEmpty()) {
        m_db.close();
        m_db = QSqlDatabase();
        QSqlDatabase::removeDatabase(m_connection);
    }
}

bool Database::open(const QString &path, QString *error)
{
    m_connection = QStringLiteral("minipos_") + QUuid::createUuid().toString(QUuid::Id128);
    m_db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), m_connection);
    m_db.setDatabaseName(path);
    if (!m_db.open()) {
        setError(error, m_db.lastError().text());
        return false;
    }
    QSqlQuery(m_db).exec(QStringLiteral("PRAGMA foreign_keys = ON"));
    return createSchema(error) && seedIfEmpty(error);
}

bool Database::createSchema(QString *error)
{
    const QStringList statements = {
        "CREATE TABLE IF NOT EXISTS users ("
        " id INTEGER PRIMARY KEY AUTOINCREMENT,"
        " username TEXT NOT NULL UNIQUE,"
        " salt TEXT NOT NULL,"
        " password_hash TEXT NOT NULL,"
        " role TEXT NOT NULL CHECK(role IN ('cashier','manager')))",

        "CREATE TABLE IF NOT EXISTS products ("
        " id INTEGER PRIMARY KEY AUTOINCREMENT,"
        " barcode TEXT NOT NULL UNIQUE,"
        " name TEXT NOT NULL,"
        " price_cents INTEGER NOT NULL CHECK(price_cents >= 0),"
        " stock INTEGER NOT NULL DEFAULT 0 CHECK(stock >= 0),"
        " low_stock_threshold INTEGER NOT NULL DEFAULT 5,"
        " category TEXT NOT NULL DEFAULT 'General')",

        "CREATE TABLE IF NOT EXISTS sales ("
        " id INTEGER PRIMARY KEY AUTOINCREMENT,"
        " created_at TEXT NOT NULL,"
        " cashier_id INTEGER,"
        " method TEXT NOT NULL,"
        " subtotal_cents INTEGER NOT NULL,"
        " discount_percent INTEGER NOT NULL,"
        " discount_cents INTEGER NOT NULL,"
        " tax_percent INTEGER NOT NULL,"
        " tax_cents INTEGER NOT NULL,"
        " total_cents INTEGER NOT NULL,"
        " tendered_cents INTEGER NOT NULL)",

        // product_id has no foreign key on purpose: deleting a product must not
        // erase history, so name and price are copied into each sale line.
        "CREATE TABLE IF NOT EXISTS sale_items ("
        " id INTEGER PRIMARY KEY AUTOINCREMENT,"
        " sale_id INTEGER NOT NULL REFERENCES sales(id) ON DELETE CASCADE,"
        " product_id INTEGER,"
        " product_name TEXT NOT NULL,"
        " unit_price_cents INTEGER NOT NULL,"
        " quantity INTEGER NOT NULL CHECK(quantity > 0),"
        " discount_cents INTEGER NOT NULL DEFAULT 0)",
    };

    for (const QString &sql : statements) {
        QSqlQuery q(m_db);
        if (!q.exec(sql)) {
            setError(error, q.lastError().text());
            return false;
        }
    }
    // Databases created before the merge lack these columns; add them in place.
    return ensureColumn("products", "category", "TEXT NOT NULL DEFAULT 'General'", error)
        && ensureColumn("sale_items", "discount_cents", "INTEGER NOT NULL DEFAULT 0", error);
}

bool Database::ensureColumn(const QString &table, const QString &column, const QString &definition, QString *error)
{
    QSqlQuery info(m_db);
    if (!info.exec(QStringLiteral("PRAGMA table_info(%1)").arg(table))) {
        setError(error, info.lastError().text());
        return false;
    }
    while (info.next())
        if (info.value(1).toString().compare(column, Qt::CaseInsensitive) == 0)
            return true;                                     // already there

    QSqlQuery alter(m_db);
    if (!alter.exec(QStringLiteral("ALTER TABLE %1 ADD COLUMN %2 %3").arg(table, column, definition))) {
        setError(error, alter.lastError().text());
        return false;
    }
    return true;
}

bool Database::seedIfEmpty(QString *error)
{
    QSqlQuery q(m_db);
    q.exec(QStringLiteral("SELECT COUNT(*) FROM users"));
    if (q.next() && q.value(0).toInt() == 0) {
        if (!addUser("manager", "manager123", Role::Manager, error)
            || !addUser("cashier", "cashier123", Role::Cashier, error))
            return false;
    }

    q.exec(QStringLiteral("SELECT COUNT(*) FROM products"));
    if (q.next() && q.value(0).toInt() == 0) {
        struct Seed { const char *barcode; const char *name; double price; int stock; const char *category; };
        const Seed items[] = {
            {"6221000000011", "Full Cream Milk 1L", 38.00, 60, "Dairy"},
            {"6221000000028", "Baladi Bread (5 pcs)", 5.00, 120, "Bakery"},
            {"6221000000035", "White Eggs (30)", 140.00, 25, "Dairy"},
            {"6221000000042", "Sugar 1kg", 32.00, 80, "Grocery"},
            {"6221000000059", "Rice 1kg", 36.50, 70, "Grocery"},
            {"6221000000066", "Pasta 400g", 14.50, 90, "Grocery"},
            {"6221000000073", "Sunflower Oil 1L", 78.00, 40, "Grocery"},
            {"6221000000080", "Black Tea 100 bags", 52.00, 35, "Beverages"},
            {"6221000000097", "Mineral Water 1.5L", 8.00, 150, "Beverages"},
            {"6221000000103", "Orange Juice 1L", 29.00, 30, "Beverages"},
            {"6221000000110", "Cheddar Cheese 200g", 65.00, 18, "Dairy"},
            {"6221000000127", "Chocolate Bar", 15.00, 4, "Snacks"},
        };
        for (const Seed &s : items) {
            Product p;
            p.barcode = s.barcode;
            p.name = s.name;
            p.priceCents = Money::fromDouble(s.price);
            p.stock = s.stock;
            p.category = s.category;
            if (!addProduct(p, error))
                return false;
        }
    }
    return true;
}

QString Database::hashPassword(const QString &salt, const QString &password)
{
    // Educational: SHA-256 with a per-user salt. A production system should use
    // a slow password hash (PBKDF2, bcrypt or Argon2).
    return QString::fromLatin1(
        QCryptographicHash::hash((salt + password).toUtf8(), QCryptographicHash::Sha256).toHex());
}

// ---- Users ---------------------------------------------------------------

bool Database::addUser(const QString &username, const QString &password, Role role, QString *error)
{
    const QString salt = QString::number(QRandomGenerator::global()->generate64(), 16);
    QSqlQuery q(m_db);
    q.prepare("INSERT INTO users(username, salt, password_hash, role) VALUES(?,?,?,?)");
    q.addBindValue(username);
    q.addBindValue(salt);
    q.addBindValue(hashPassword(salt, password));
    q.addBindValue(role == Role::Manager ? "manager" : "cashier");
    if (!q.exec()) {
        setError(error, friendlySqlError(q.lastError()));
        return false;
    }
    return true;
}

Database::User Database::authenticate(const QString &username, const QString &password)
{
    QSqlQuery q(m_db);
    q.prepare("SELECT id, salt, password_hash, role FROM users WHERE username = ?");
    q.addBindValue(username.trimmed());
    if (!q.exec() || !q.next())
        return {};
    if (hashPassword(q.value(1).toString(), password) != q.value(2).toString())
        return {};
    User u;
    u.id = q.value(0).toInt();
    u.username = username.trimmed();
    u.role = q.value(3).toString() == "manager" ? Role::Manager : Role::Cashier;
    return u;
}

// ---- Products ------------------------------------------------------------

QVector<Product> Database::allProducts(const QString &filter)
{
    QVector<Product> result;
    QSqlQuery q(m_db);
    const QString f = filter.trimmed();
    if (f.isEmpty()) {
        q.prepare(QStringLiteral("SELECT %1 FROM products ORDER BY name").arg(kProductColumns));
    } else {
        q.prepare(QStringLiteral("SELECT %1 FROM products WHERE name LIKE ? OR barcode LIKE ? ORDER BY name")
                      .arg(kProductColumns));
        q.addBindValue("%" + f + "%");
        q.addBindValue("%" + f + "%");
    }
    if (q.exec())
        while (q.next())
            result.append(productFromQuery(q));
    return result;
}

Product Database::productByBarcode(const QString &barcode)
{
    QSqlQuery q(m_db);
    q.prepare(QStringLiteral("SELECT %1 FROM products WHERE barcode = ?").arg(kProductColumns));
    q.addBindValue(barcode.trimmed());
    if (q.exec() && q.next())
        return productFromQuery(q);
    return {};
}

Product Database::productById(int id)
{
    QSqlQuery q(m_db);
    q.prepare(QStringLiteral("SELECT %1 FROM products WHERE id = ?").arg(kProductColumns));
    q.addBindValue(id);
    if (q.exec() && q.next())
        return productFromQuery(q);
    return {};
}

bool Database::addProduct(Product &p, QString *error)
{
    QSqlQuery q(m_db);
    q.prepare("INSERT INTO products(barcode, name, price_cents, stock, low_stock_threshold, category) VALUES(?,?,?,?,?,?)");
    q.addBindValue(p.barcode.trimmed());
    q.addBindValue(p.name.trimmed());
    q.addBindValue(p.priceCents);
    q.addBindValue(p.stock);
    q.addBindValue(p.lowStockThreshold);
    q.addBindValue(p.category.trimmed().isEmpty() ? QStringLiteral("General") : p.category.trimmed());
    if (!q.exec()) {
        setError(error, friendlySqlError(q.lastError()));
        return false;
    }
    p.id = q.lastInsertId().toInt();
    return true;
}

bool Database::updateProduct(const Product &p, QString *error)
{
    QSqlQuery q(m_db);
    q.prepare("UPDATE products SET barcode=?, name=?, price_cents=?, stock=?, low_stock_threshold=?, category=? WHERE id=?");
    q.addBindValue(p.barcode.trimmed());
    q.addBindValue(p.name.trimmed());
    q.addBindValue(p.priceCents);
    q.addBindValue(p.stock);
    q.addBindValue(p.lowStockThreshold);
    q.addBindValue(p.category.trimmed().isEmpty() ? QStringLiteral("General") : p.category.trimmed());
    q.addBindValue(p.id);
    if (!q.exec()) {
        setError(error, friendlySqlError(q.lastError()));
        return false;
    }
    return true;
}

bool Database::deleteProduct(int id, QString *error)
{
    QSqlQuery q(m_db);
    q.prepare("DELETE FROM products WHERE id = ?");
    q.addBindValue(id);
    if (!q.exec()) {
        setError(error, q.lastError().text());
        return false;
    }
    return true;
}

bool Database::adjustStock(int id, int delta, QString *error)
{
    QSqlQuery q(m_db);
    q.prepare("UPDATE products SET stock = stock + ? WHERE id = ? AND stock + ? >= 0");
    q.addBindValue(delta);
    q.addBindValue(id);
    q.addBindValue(delta);
    if (!q.exec() || q.numRowsAffected() != 1) {
        setError(error, QObject::tr("Stock cannot go below zero."));
        return false;
    }
    return true;
}

// ---- Sales ---------------------------------------------------------------

int Database::recordSale(const Cart &cart, int cashierId, qint64 tenderedCents,
                         const QString &method, QString *error)
{
    if (cart.isEmpty()) {
        setError(error, QObject::tr("The cart is empty."));
        return -1;
    }
    if (tenderedCents < cart.totalCents()) {
        setError(error, QObject::tr("The amount paid is less than the total."));
        return -1;
    }

    // One transaction: either the whole sale is saved and stock is reduced,
    // or nothing changes at all.
    if (!m_db.transaction()) {
        setError(error, m_db.lastError().text());
        return -1;
    }

    QSqlQuery q(m_db);
    q.prepare("INSERT INTO sales(created_at, cashier_id, method, subtotal_cents, discount_percent,"
              " discount_cents, tax_percent, tax_cents, total_cents, tendered_cents)"
              " VALUES(?,?,?,?,?,?,?,?,?,?)");
    q.addBindValue(QDateTime::currentDateTime().toString(Qt::ISODate));
    q.addBindValue(cashierId);
    q.addBindValue(method);
    q.addBindValue(cart.subtotalCents());
    q.addBindValue(cart.discountPercent());
    q.addBindValue(cart.discountCents());
    q.addBindValue(cart.taxPercent());
    q.addBindValue(cart.taxCents());
    q.addBindValue(cart.totalCents());
    q.addBindValue(tenderedCents);
    if (!q.exec()) {
        setError(error, q.lastError().text());
        m_db.rollback();
        return -1;
    }
    const int saleId = q.lastInsertId().toInt();

    for (const Cart::Line &line : cart.lines()) {
        // The "stock >= ?" condition makes overselling impossible, even if two
        // cashiers sell the last item at the same moment.
        QSqlQuery stock(m_db);
        stock.prepare("UPDATE products SET stock = stock - ? WHERE id = ? AND stock >= ?");
        stock.addBindValue(line.quantity);
        stock.addBindValue(line.product.id);
        stock.addBindValue(line.quantity);
        if (!stock.exec() || stock.numRowsAffected() != 1) {
            setError(error, QObject::tr("Not enough stock for \"%1\".").arg(line.product.name));
            m_db.rollback();
            return -1;
        }

        QSqlQuery item(m_db);
        item.prepare("INSERT INTO sale_items(sale_id, product_id, product_name, unit_price_cents, quantity, discount_cents)"
                     " VALUES(?,?,?,?,?,?)");
        item.addBindValue(saleId);
        item.addBindValue(line.product.id);
        item.addBindValue(line.product.name);
        item.addBindValue(line.product.priceCents);
        item.addBindValue(line.quantity);
        item.addBindValue(qMin(line.discountCents, line.grossCents()));
        if (!item.exec()) {
            setError(error, item.lastError().text());
            m_db.rollback();
            return -1;
        }
    }

    if (!m_db.commit()) {
        setError(error, m_db.lastError().text());
        m_db.rollback();
        return -1;
    }
    return saleId;
}

SaleDetail Database::saleDetail(int saleId)
{
    SaleDetail d;
    QSqlQuery q(m_db);
    q.prepare("SELECT s.id, s.created_at, COALESCE(u.username,'?'), s.method, s.subtotal_cents,"
              " s.discount_percent, s.discount_cents, s.tax_percent, s.tax_cents, s.total_cents,"
              " s.tendered_cents FROM sales s LEFT JOIN users u ON u.id = s.cashier_id WHERE s.id = ?");
    q.addBindValue(saleId);
    if (!q.exec() || !q.next())
        return d;
    d.id = q.value(0).toInt();
    d.createdAt = QDateTime::fromString(q.value(1).toString(), Qt::ISODate);
    d.cashier = q.value(2).toString();
    d.method = q.value(3).toString();
    d.subtotalCents = q.value(4).toLongLong();
    d.discountPercent = q.value(5).toInt();
    d.discountCents = q.value(6).toLongLong();
    d.taxPercent = q.value(7).toInt();
    d.taxCents = q.value(8).toLongLong();
    d.totalCents = q.value(9).toLongLong();
    d.tenderedCents = q.value(10).toLongLong();

    QSqlQuery items(m_db);
    items.prepare("SELECT product_name, quantity, unit_price_cents, discount_cents FROM sale_items WHERE sale_id = ? ORDER BY id");
    items.addBindValue(saleId);
    if (items.exec())
        while (items.next())
            d.lines.append(SaleLine{items.value(0).toString(), items.value(1).toInt(),
                                    items.value(2).toLongLong(), items.value(3).toLongLong()});
    return d;
}

// ---- Reports -------------------------------------------------------------

DailySummary Database::summary(const QDate &from, const QDate &to)
{
    DailySummary s;
    QSqlQuery q(m_db);
    q.prepare("SELECT COUNT(*), COALESCE(SUM(total_cents),0), COALESCE(SUM(tax_cents),0)"
              " FROM sales WHERE date(created_at) BETWEEN ? AND ?");
    q.addBindValue(from.toString(Qt::ISODate));
    q.addBindValue(to.toString(Qt::ISODate));
    if (q.exec() && q.next()) {
        s.salesCount = q.value(0).toInt();
        s.revenueCents = q.value(1).toLongLong();
        s.taxCents = q.value(2).toLongLong();
    }
    QSqlQuery items(m_db);
    items.prepare("SELECT COALESCE(SUM(si.quantity),0) FROM sale_items si"
                  " JOIN sales s ON s.id = si.sale_id WHERE date(s.created_at) BETWEEN ? AND ?");
    items.addBindValue(from.toString(Qt::ISODate));
    items.addBindValue(to.toString(Qt::ISODate));
    if (items.exec() && items.next())
        s.itemsSold = items.value(0).toInt();
    return s;
}

QVector<TopSeller> Database::topSellers(const QDate &from, const QDate &to, int limit)
{
    QVector<TopSeller> result;
    QSqlQuery q(m_db);
    q.prepare("SELECT si.product_name, SUM(si.quantity) AS qty, SUM(si.quantity * si.unit_price_cents - si.discount_cents)"
              " FROM sale_items si JOIN sales s ON s.id = si.sale_id"
              " WHERE date(s.created_at) BETWEEN ? AND ?"
              " GROUP BY si.product_name ORDER BY qty DESC, si.product_name LIMIT ?");
    q.addBindValue(from.toString(Qt::ISODate));
    q.addBindValue(to.toString(Qt::ISODate));
    q.addBindValue(limit);
    if (q.exec())
        while (q.next())
            result.append(TopSeller{q.value(0).toString(), q.value(1).toInt(), q.value(2).toLongLong()});
    return result;
}

QVector<SaleRow> Database::sales(const QDate &from, const QDate &to, int limit)
{
    QVector<SaleRow> result;
    QSqlQuery q(m_db);
    q.prepare("SELECT s.id, s.created_at, COALESCE(u.username,'?'), s.total_cents"
              " FROM sales s LEFT JOIN users u ON u.id = s.cashier_id"
              " WHERE date(s.created_at) BETWEEN ? AND ? ORDER BY s.id DESC LIMIT ?");
    q.addBindValue(from.toString(Qt::ISODate));
    q.addBindValue(to.toString(Qt::ISODate));
    q.addBindValue(limit);
    if (q.exec())
        while (q.next())
            result.append(SaleRow{q.value(0).toInt(),
                                  QDateTime::fromString(q.value(1).toString(), Qt::ISODate),
                                  q.value(2).toString(), q.value(3).toLongLong()});
    return result;
}

QVector<SaleReportRow> Database::saleReportRows(const QDate &from, const QDate &to)
{
    QVector<SaleReportRow> result;
    QSqlQuery q(m_db);
    q.prepare("SELECT s.id, s.created_at, COALESCE(u.username,'?'), s.total_cents,"
              " COALESCE((SELECT SUM(quantity) FROM sale_items WHERE sale_id = s.id), 0)"
              " FROM sales s LEFT JOIN users u ON u.id = s.cashier_id"
              " WHERE date(s.created_at) BETWEEN ? AND ? ORDER BY s.id");
    q.addBindValue(from.toString(Qt::ISODate));
    q.addBindValue(to.toString(Qt::ISODate));
    if (q.exec())
        while (q.next()) {
            SaleReportRow r;
            r.id = q.value(0).toInt();
            r.createdAt = QDateTime::fromString(q.value(1).toString(), Qt::ISODate);
            r.cashier = q.value(2).toString();
            r.totalCents = q.value(3).toLongLong();
            r.itemCount = q.value(4).toInt();
            result.append(r);
        }
    return result;
}

QVector<ProductSalesRow> Database::productSalesRows(const QDate &from, const QDate &to)
{
    QVector<ProductSalesRow> result;
    QSqlQuery q(m_db);
    // Category comes from the live product row; sales of deleted products fall back to "General".
    q.prepare("SELECT si.product_name, COALESCE(p.category, 'General'), date(s.created_at),"
              " SUM(si.quantity), SUM(si.quantity * si.unit_price_cents - si.discount_cents)"
              " FROM sale_items si JOIN sales s ON s.id = si.sale_id"
              " LEFT JOIN products p ON p.id = si.product_id"
              " WHERE date(s.created_at) BETWEEN ? AND ?"
              " GROUP BY si.product_name, COALESCE(p.category, 'General'), date(s.created_at)");
    q.addBindValue(from.toString(Qt::ISODate));
    q.addBindValue(to.toString(Qt::ISODate));
    if (q.exec())
        while (q.next())
            result.append(ProductSalesRow{q.value(0).toString(), q.value(1).toString(),
                                          QDate::fromString(q.value(2).toString(), Qt::ISODate),
                                          q.value(3).toInt(), q.value(4).toLongLong()});
    return result;
}
