#ifndef CART_H
#define CART_H

#include "models/Product.h"

#include <QAbstractTableModel>
#include <QVector>

// The current sale. It is a table model so the Checkout screen can show it
// directly in a QTableView, and it also does all the money maths.
class Cart : public QAbstractTableModel
{
    Q_OBJECT
public:
    enum Column { Name = 0, UnitPrice, Quantity, LineTotal, ColumnCount };
    enum class AddResult { Ok, NotEnoughStock, Invalid };

    struct Line
    {
        Product product;
        int quantity = 0;
        qint64 discountCents = 0;                    // fixed amount off this line
        qint64 grossCents() const { return product.priceCents * quantity; }
        qint64 totalCents() const { return grossCents(); }   // before the line discount
        qint64 netCents() const { return qMax<qint64>(0, grossCents() - discountCents); }
    };

    explicit Cart(QObject *parent = nullptr);

    // Cart operations
    AddResult addProduct(const Product &product, int quantity = 1);
    bool setQuantity(int row, int quantity);   // false if quantity < 1 or above stock
    void removeLine(int row);
    void clear();
    bool isEmpty() const { return m_lines.isEmpty(); }
    const QVector<Line> &lines() const { return m_lines; }
    int itemCount() const;                      // total units, not lines

    // Per-line discount (fixed amount in cents, clamped to the line's value)
    bool setLineDiscount(int row, qint64 cents);
    qint64 lineDiscountsCents() const;

    // Pricing
    void setDiscountPercent(int percent);       // clamped to 0..100
    void setTaxPercent(int percent);            // clamped to 0..100
    int discountPercent() const { return m_discountPercent; }
    int taxPercent() const { return m_taxPercent; }
    qint64 subtotalCents() const;
    qint64 discountCents() const;               // line discounts + whole-cart percent
    qint64 taxCents() const;
    qint64 totalCents() const;

    // QAbstractTableModel
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override;

signals:
    void totalsChanged();
    void problem(const QString &message);       // e.g. "Not enough stock"

private:
    QVector<Line> m_lines;
    int m_discountPercent = 0;
    int m_taxPercent = 14;                      // Egyptian VAT
};

#endif // CART_H
