#include "ui/InventoryPage.h"
#include "models/Money.h"
#include "ui/ProductDialog.h"

#include <QBrush>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

namespace {
enum Col { ColBarcode, ColName, ColCategory, ColPrice, ColStock, ColAlert, ColCount };
constexpr int IdRole = Qt::UserRole + 1;
}

InventoryPage::InventoryPage(Database &db, QWidget *parent) : QWidget(parent), m_db(db)
{
    m_search = new QLineEdit;
    m_search->setPlaceholderText(tr("Search by name or barcode"));
    m_search->setClearButtonEnabled(true);

    auto *add = new QPushButton(tr("Add product"));
    auto *edit = new QPushButton(tr("Edit"));
    auto *restock = new QPushButton(tr("Restock"));
    auto *del = new QPushButton(tr("Delete"));

    auto *top = new QHBoxLayout;
    top->addWidget(m_search, 1);
    top->addWidget(add);
    top->addWidget(edit);
    top->addWidget(restock);
    top->addWidget(del);

    m_table = new QTableWidget(0, ColCount);
    m_table->setHorizontalHeaderLabels({tr("Barcode"), tr("Name"), tr("Category"), tr("Price"), tr("Stock"), tr("Alert at")});
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->verticalHeader()->hide();
    m_table->horizontalHeader()->setSectionResizeMode(ColName, QHeaderView::Stretch);

    m_summary = new QLabel;

    auto *layout = new QVBoxLayout(this);
    layout->addLayout(top);
    layout->addWidget(m_table, 1);
    layout->addWidget(m_summary);

    connect(m_search, &QLineEdit::textChanged, this, &InventoryPage::refresh);
    connect(add, &QPushButton::clicked, this, &InventoryPage::onAdd);
    connect(edit, &QPushButton::clicked, this, &InventoryPage::onEdit);
    connect(restock, &QPushButton::clicked, this, &InventoryPage::onRestock);
    connect(del, &QPushButton::clicked, this, &InventoryPage::onDelete);
    connect(m_table, &QTableWidget::cellDoubleClicked, this, &InventoryPage::onEdit);

    refresh();
}

void InventoryPage::refresh()
{
    const int keepId = selectedProductId();
    const QVector<Product> products = m_db.allProducts(m_search->text());

    m_table->setRowCount(products.size());
    int low = 0;
    for (int r = 0; r < products.size(); ++r) {
        const Product &p = products.at(r);
        const QStringList cells = {p.barcode, p.name, p.category, Money::format(p.priceCents),
                                   QString::number(p.stock), QString::number(p.lowStockThreshold)};
        for (int c = 0; c < ColCount; ++c) {
            auto *item = new QTableWidgetItem(cells.at(c));
            if (c == ColPrice || c == ColStock || c == ColAlert)
                item->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
            if (p.isLowStock()) {                     // highlight rows that need restocking
                item->setBackground(QBrush(QColor("#f5b7b1")));
                item->setForeground(QBrush(QColor("#641e16")));
            }
            if (c == 0)
                item->setData(IdRole, p.id);
            m_table->setItem(r, c, item);
        }
        if (p.isLowStock())
            ++low;
        if (p.id == keepId)
            m_table->selectRow(r);
    }
    m_summary->setText(tr("%1 products  |  %2 low on stock (highlighted)").arg(products.size()).arg(low));
}

int InventoryPage::selectedProductId() const
{
    const int row = m_table->currentRow();
    if (row < 0 || !m_table->item(row, 0))
        return -1;
    return m_table->item(row, 0)->data(IdRole).toInt();
}

void InventoryPage::onAdd()
{
    ProductDialog dlg(Product(), knownCategories(), this);
    if (dlg.exec() != QDialog::Accepted)
        return;
    Product p = dlg.product();
    QString error;
    if (!m_db.addProduct(p, &error))
        QMessageBox::warning(this, tr("Could not add product"), error);
    refresh();
    emit productsChanged();
}

void InventoryPage::onEdit()
{
    const int id = selectedProductId();
    if (id < 0) {
        QMessageBox::information(this, tr("Edit product"), tr("Select a product first."));
        return;
    }
    ProductDialog dlg(m_db.productById(id), knownCategories(), this);
    if (dlg.exec() != QDialog::Accepted)
        return;
    QString error;
    if (!m_db.updateProduct(dlg.product(), &error))
        QMessageBox::warning(this, tr("Could not save product"), error);
    refresh();
    emit productsChanged();
}

void InventoryPage::onRestock()
{
    const int id = selectedProductId();
    if (id < 0) {
        QMessageBox::information(this, tr("Restock"), tr("Select a product first."));
        return;
    }
    bool ok = false;
    const int amount = QInputDialog::getInt(this, tr("Restock"), tr("Units received:"), 10, 1, 100000, 1, &ok);
    if (!ok)
        return;
    QString error;
    if (!m_db.adjustStock(id, amount, &error))
        QMessageBox::warning(this, tr("Restock"), error);
    refresh();
    emit productsChanged();
}

void InventoryPage::onDelete()
{
    const int id = selectedProductId();
    if (id < 0) {
        QMessageBox::information(this, tr("Delete product"), tr("Select a product first."));
        return;
    }
    const Product p = m_db.productById(id);
    if (QMessageBox::question(this, tr("Delete product"),
                              tr("Delete \"%1\"? Past sales keep their history.").arg(p.name)) != QMessageBox::Yes)
        return;
    QString error;
    if (!m_db.deleteProduct(id, &error))
        QMessageBox::warning(this, tr("Delete product"), error);
    refresh();
    emit productsChanged();
}

QStringList InventoryPage::knownCategories() const
{
    QStringList result;
    for (const Product &p : m_db.allProducts())
        if (!p.category.isEmpty() && !result.contains(p.category))
            result << p.category;
    result.sort(Qt::CaseInsensitive);
    return result;
}
