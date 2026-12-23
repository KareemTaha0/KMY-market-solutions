#include "models/Cart.h"
#include "models/Money.h"

#include <QtGlobal>

Cart::Cart(QObject *parent) : QAbstractTableModel(parent) {}

Cart::AddResult Cart::addProduct(const Product &product, int quantity)
{
    if (!product.isValid() || quantity <= 0)
        return AddResult::Invalid;

    for (int i = 0; i < m_lines.size(); ++i) {
        if (m_lines[i].product.id != product.id)
            continue;
        if (m_lines[i].quantity + quantity > product.stock)
            return AddResult::NotEnoughStock;
        m_lines[i].product = product;           // refresh price/stock snapshot
        m_lines[i].quantity += quantity;
        m_lines[i].discountCents = qMin(m_lines[i].discountCents, m_lines[i].grossCents());
        emit dataChanged(index(i, 0), index(i, ColumnCount - 1));
        emit totalsChanged();
        return AddResult::Ok;
    }

    if (quantity > product.stock)
        return AddResult::NotEnoughStock;

    beginInsertRows(QModelIndex(), m_lines.size(), m_lines.size());
    m_lines.append(Line{product, quantity});
    endInsertRows();
    emit totalsChanged();
    return AddResult::Ok;
}

bool Cart::setQuantity(int row, int quantity)
{
    if (row < 0 || row >= m_lines.size() || quantity < 1)
        return false;
    if (quantity > m_lines[row].product.stock)
        return false;
    m_lines[row].quantity = quantity;
    m_lines[row].discountCents = qMin(m_lines[row].discountCents, m_lines[row].grossCents());
    emit dataChanged(index(row, 0), index(row, ColumnCount - 1));
    emit totalsChanged();
    return true;
}

void Cart::removeLine(int row)
{
    if (row < 0 || row >= m_lines.size())
        return;
    beginRemoveRows(QModelIndex(), row, row);
    m_lines.removeAt(row);
    endRemoveRows();
    emit totalsChanged();
}

void Cart::clear()
{
    if (m_lines.isEmpty())
        return;
    beginResetModel();
    m_lines.clear();
    endResetModel();
    emit totalsChanged();
}

int Cart::itemCount() const
{
    int n = 0;
    for (const Line &l : m_lines)
        n += l.quantity;
    return n;
}

void Cart::setDiscountPercent(int percent)
{
    m_discountPercent = qBound(0, percent, 100);
    emit totalsChanged();
}

void Cart::setTaxPercent(int percent)
{
    m_taxPercent = qBound(0, percent, 100);
    emit totalsChanged();
}

qint64 Cart::subtotalCents() const
{
    qint64 sum = 0;
    for (const Line &l : m_lines)
        sum += l.totalCents();
    return sum;
}

bool Cart::setLineDiscount(int row, qint64 cents)
{
    if (row < 0 || row >= m_lines.size() || cents < 0)
        return false;
    m_lines[row].discountCents = qMin(cents, m_lines[row].grossCents());
    emit dataChanged(index(row, 0), index(row, ColumnCount - 1));
    emit totalsChanged();
    return true;
}

qint64 Cart::lineDiscountsCents() const
{
    qint64 sum = 0;
    for (const Line &l : m_lines)
        sum += qMin(l.discountCents, l.grossCents());
    return sum;
}

// Line discounts first, then the optional whole-cart percentage on what is left.
qint64 Cart::discountCents() const
{
    const qint64 lines = lineDiscountsCents();
    return lines + Money::percentOf(subtotalCents() - lines, m_discountPercent);
}

qint64 Cart::taxCents() const
{
    return Money::percentOf(subtotalCents() - discountCents(), m_taxPercent);
}

qint64 Cart::totalCents() const
{
    return subtotalCents() - discountCents() + taxCents();
}

// ---- QAbstractTableModel -------------------------------------------------

int Cart::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_lines.size();
}

int Cart::columnCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : ColumnCount;
}

QVariant Cart::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_lines.size())
        return {};
    const Line &l = m_lines.at(index.row());

    if (role == Qt::DisplayRole) {
        switch (index.column()) {
        case Name:      return l.product.name;
        case UnitPrice: return Money::format(l.product.priceCents);
        case Quantity:  return l.quantity;
        case LineTotal: return Money::format(l.netCents());
        }
    } else if (role == Qt::EditRole && index.column() == Quantity) {
        return l.quantity;
    } else if (role == Qt::TextAlignmentRole && index.column() != Name) {
        return int(Qt::AlignRight | Qt::AlignVCenter);
    }
    return {};
}

QVariant Cart::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation != Qt::Horizontal || role != Qt::DisplayRole)
        return {};
    switch (section) {
    case Name:      return tr("Item");
    case UnitPrice: return tr("Price");
    case Quantity:  return tr("Qty");
    case LineTotal: return tr("Total");
    }
    return {};
}

Qt::ItemFlags Cart::flags(const QModelIndex &index) const
{
    Qt::ItemFlags f = QAbstractTableModel::flags(index);
    if (index.column() == Quantity)
        f |= Qt::ItemIsEditable;                // double-click Qty to change it
    return f;
}

bool Cart::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (role != Qt::EditRole || !index.isValid() || index.column() != Quantity)
        return false;
    bool ok = false;
    const int q = value.toInt(&ok);
    if (!ok || !setQuantity(index.row(), q)) {
        emit problem(tr("Quantity must be between 1 and the stock available (%1).")
                         .arg(m_lines.value(index.row()).product.stock));
        return false;
    }
    return true;
}
