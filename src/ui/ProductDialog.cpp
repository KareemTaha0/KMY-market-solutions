#include "ui/ProductDialog.h"
#include "models/Money.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QMessageBox>
#include <QSpinBox>
#include <QVBoxLayout>

ProductDialog::ProductDialog(const Product &initial, const QStringList &knownCategories, QWidget *parent)
    : QDialog(parent), m_product(initial)
{
    setWindowTitle(initial.isValid() ? tr("Edit product") : tr("Add product"));

    m_barcode = new QLineEdit(initial.barcode);
    m_name = new QLineEdit(initial.name);
    // Editable combo: pick an existing category or type a new one.
    m_category = new QComboBox;
    m_category->setEditable(true);
    QStringList categories = knownCategories;
    if (!categories.contains(QStringLiteral("General")))
        categories.prepend(QStringLiteral("General"));
    m_category->addItems(categories);
    m_category->setCurrentText(initial.category);
    m_price = new QDoubleSpinBox;
    m_price->setRange(0.01, 1000000);
    m_price->setDecimals(2);
    m_price->setSuffix(" EGP");
    m_price->setValue(initial.isValid() ? Money::toDouble(initial.priceCents) : 1.00);
    m_stock = new QSpinBox;
    m_stock->setRange(0, 1000000);
    m_stock->setValue(initial.stock);
    m_threshold = new QSpinBox;
    m_threshold->setRange(0, 1000000);
    m_threshold->setValue(initial.lowStockThreshold);

    auto *form = new QFormLayout;
    form->addRow(tr("Barcode"), m_barcode);
    form->addRow(tr("Name"), m_name);
    form->addRow(tr("Category"), m_category);
    form->addRow(tr("Price"), m_price);
    form->addRow(tr("Stock"), m_stock);
    form->addRow(tr("Low-stock alert at"), m_threshold);

    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel);
    connect(buttons, &QDialogButtonBox::accepted, this, &ProductDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    auto *layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(buttons);
    setMinimumWidth(360);
}

Product ProductDialog::product() const
{
    Product p = m_product;
    p.barcode = m_barcode->text().trimmed();
    p.name = m_name->text().trimmed();
    p.category = m_category->currentText().trimmed().isEmpty() ? QStringLiteral("General")
                                                              : m_category->currentText().trimmed();
    p.priceCents = Money::fromDouble(m_price->value());
    p.stock = m_stock->value();
    p.lowStockThreshold = m_threshold->value();
    return p;
}

void ProductDialog::accept()
{
    if (m_barcode->text().trimmed().isEmpty() || m_name->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, tr("Missing data"), tr("Barcode and name are required."));
        return;
    }
    QDialog::accept();
}
