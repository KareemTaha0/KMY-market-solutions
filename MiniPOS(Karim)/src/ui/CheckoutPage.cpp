#include "ui/CheckoutPage.h"
#include "models/Money.h"
#include "ui/PaymentDialog.h"
#include "ui/ReceiptDialog.h"

#include <QCompleter>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QStringListModel>
#include <QTableView>
#include <QTimer>
#include <QVBoxLayout>

CheckoutPage::CheckoutPage(Database &db, const Database::User &user, QWidget *parent)
    : QWidget(parent), m_db(db), m_user(user)
{
    // ---- left side: scan field, cart table, cart buttons -------------------
    m_scan = new QLineEdit;
    m_scan->setPlaceholderText(tr("Search a product by name (e.g. \"milk\") or scan a barcode"));
    m_scan->setClearButtonEnabled(true);

    // Live search: while typing, a popup lists every product whose name,
    // price text or barcode CONTAINS the typed letters. Pick one to add it.
    m_suggestions = new QStringListModel(this);
    m_completer = new QCompleter(m_suggestions, this);
    m_completer->setCaseSensitivity(Qt::CaseInsensitive);
    m_completer->setFilterMode(Qt::MatchContains);
    m_completer->setMaxVisibleItems(10);
    m_scan->setCompleter(m_completer);
    m_qty = new QSpinBox;
    m_qty->setRange(1, 999);
    m_qty->setPrefix(tr("Qty "));
    auto *addButton = new QPushButton(tr("Add"));

    auto *scanRow = new QHBoxLayout;
    scanRow->addWidget(m_scan, 1);
    scanRow->addWidget(m_qty);
    scanRow->addWidget(addButton);

    m_table = new QTableView;
    m_table->setModel(&m_cart);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setAlternatingRowColors(true);
    m_table->verticalHeader()->hide();
    m_table->horizontalHeader()->setSectionResizeMode(Cart::Name, QHeaderView::Stretch);
    m_table->setToolTip(tr("Double-click a quantity to change it"));

    m_remove = new QPushButton(tr("Remove selected"));
    m_void = new QPushButton(tr("Void sale"));
    auto *cartButtons = new QHBoxLayout;
    cartButtons->addWidget(m_remove);
    cartButtons->addWidget(m_void);
    cartButtons->addStretch();

    auto *left = new QVBoxLayout;
    left->addLayout(scanRow);
    left->addWidget(m_table, 1);
    left->addLayout(cartButtons);

    // ---- right side: totals and Pay button ---------------------------------
    m_discount = new QSpinBox;
    m_discount->setRange(0, 50);
    m_discount->setSuffix(" %");
    m_discount->setEnabled(m_user.isManager());       // only managers can give discounts
    if (!m_user.isManager())
        m_discount->setToolTip(tr("Only managers can apply discounts"));

    m_subtotal = new QLabel;
    m_discountLabel = new QLabel;
    m_tax = new QLabel;
    m_total = new QLabel;
    m_total->setStyleSheet("font-size: 28px; font-weight: bold;");
    for (QLabel *l : {m_subtotal, m_discountLabel, m_tax, m_total})
        l->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    auto *grid = new QGridLayout;
    grid->addWidget(new QLabel(tr("Subtotal")), 0, 0);
    grid->addWidget(m_subtotal, 0, 1);
    grid->addWidget(new QLabel(tr("Discount")), 1, 0);
    grid->addWidget(m_discount, 1, 1);
    grid->addWidget(new QLabel(tr("Discount amount")), 2, 0);
    grid->addWidget(m_discountLabel, 2, 1);
    m_tax->setToolTip(tr("Value added tax"));
    grid->addWidget(new QLabel(tr("VAT (%1%)").arg(m_cart.taxPercent())), 3, 0);
    grid->addWidget(m_tax, 3, 1);

    auto *totalsBox = new QGroupBox(tr("Order summary"));
    auto *totalsLayout = new QVBoxLayout(totalsBox);
    totalsLayout->addLayout(grid);
    totalsLayout->addSpacing(8);
    totalsLayout->addWidget(new QLabel(tr("TOTAL")));
    totalsLayout->addWidget(m_total);

    m_pay = new QPushButton(tr("PAY"));
    m_pay->setMinimumHeight(56);
    m_pay->setStyleSheet("font-size: 20px; font-weight: bold; background-color: #27ae60; color: white;");

    m_message = new QLabel;
    m_message->setWordWrap(true);

    auto *right = new QVBoxLayout;
    right->addWidget(totalsBox);
    right->addWidget(m_pay);
    right->addWidget(m_message);
    right->addStretch();

    auto *rightHolder = new QWidget;
    rightHolder->setLayout(right);
    rightHolder->setFixedWidth(300);

    auto *main = new QHBoxLayout(this);
    main->addLayout(left, 1);
    main->addWidget(rightHolder);

    // ---- wiring -------------------------------------------------------------
    connect(m_completer, QOverload<const QString &>::of(&QCompleter::activated),
            this, &CheckoutPage::onSuggestionChosen);
    connect(m_scan, &QLineEdit::returnPressed, this, &CheckoutPage::onScan);
    connect(addButton, &QPushButton::clicked, this, &CheckoutPage::onScan);
    connect(m_remove, &QPushButton::clicked, this, &CheckoutPage::onRemove);
    connect(m_void, &QPushButton::clicked, this, &CheckoutPage::onVoid);
    connect(m_pay, &QPushButton::clicked, this, &CheckoutPage::onPay);
    connect(m_discount, &QSpinBox::valueChanged, &m_cart, &Cart::setDiscountPercent);
    connect(&m_cart, &Cart::totalsChanged, this, &CheckoutPage::updateTotals);
    connect(&m_cart, &Cart::problem, this, [this](const QString &t) { showMessage(t, true); });

    refreshProducts();
    updateTotals();
}

void CheckoutPage::focusScanField()
{
    m_scan->setFocus();
}

void CheckoutPage::refreshProducts()
{
    m_entryToId.clear();
    QStringList entries;
    for (const Product &p : m_db.allProducts()) {
        const QString entry = QStringLiteral("%1  -  %2  (stock %3)  [%4]")
                                  .arg(p.name, Money::format(p.priceCents))
                                  .arg(p.stock)
                                  .arg(p.barcode);
        entries << entry;
        m_entryToId.insert(entry, p.id);
    }
    m_suggestions->setStringList(entries);
}

void CheckoutPage::onSuggestionChosen(const QString &entry)
{
    const int id = m_entryToId.value(entry, 0);
    if (id > 0)
        addToCart(m_db.productById(id));        // fresh price and stock from the database

    // The completer writes the chosen text into the box after this signal, so clear it afterwards.
    QTimer::singleShot(0, this, [this] {
        m_scan->clear();
        m_qty->setValue(1);
        m_scan->setFocus();
    });
}

void CheckoutPage::onScan()
{
    const QString text = m_scan->text().trimmed();
    if (text.isEmpty())
        return;

    // 1. exact barcode (what a scanner sends)
    Product product = m_db.productByBarcode(text);

    // 2. otherwise search by name / partial barcode
    if (!product.isValid()) {
        const QVector<Product> matches = m_db.allProducts(text);
        if (matches.isEmpty()) {
            showMessage(tr("No product found for \"%1\".").arg(text), true);
            return;
        }
        if (matches.size() == 1) {
            product = matches.first();
        } else {
            QStringList names;
            for (const Product &m : matches)
                names << QStringLiteral("%1  -  %2").arg(m.name, Money::format(m.priceCents));
            bool ok = false;
            const QString chosen = QInputDialog::getItem(this, tr("Choose product"),
                                                         tr("Several products match:"), names, 0, false, &ok);
            if (!ok)
                return;
            product = matches.at(names.indexOf(chosen));
        }
    }
    addToCart(product);
    m_scan->clear();
    m_qty->setValue(1);
    m_scan->setFocus();
}

void CheckoutPage::addToCart(const Product &product)
{
    switch (m_cart.addProduct(product, m_qty->value())) {
    case Cart::AddResult::Ok:
        showMessage(tr("Added %1").arg(product.name), false);
        m_table->scrollToBottom();
        break;
    case Cart::AddResult::NotEnoughStock:
        showMessage(tr("Not enough stock for %1 (only %2 left).").arg(product.name).arg(product.stock), true);
        break;
    case Cart::AddResult::Invalid:
        showMessage(tr("Invalid product."), true);
        break;
    }
}

void CheckoutPage::onRemove()
{
    const QModelIndex idx = m_table->currentIndex();
    if (!idx.isValid()) {
        showMessage(tr("Select a line first."), true);
        return;
    }
    m_cart.removeLine(idx.row());
}

void CheckoutPage::onVoid()
{
    if (m_cart.isEmpty())
        return;
    if (QMessageBox::question(this, tr("Void sale"), tr("Remove all items from this sale?")) == QMessageBox::Yes) {
        m_cart.clear();
        m_discount->setValue(0);
        showMessage(tr("Sale voided."), false);
    }
}

void CheckoutPage::onPay()
{
    if (m_cart.isEmpty()) {
        showMessage(tr("The cart is empty."), true);
        return;
    }
    PaymentDialog dlg(m_cart.totalCents(), this);
    if (dlg.exec() != QDialog::Accepted)
        return;

    QString error;
    const int saleId = m_db.recordSale(m_cart, m_user.id, dlg.tenderedCents(), dlg.method(), &error);
    if (saleId < 0) {
        QMessageBox::warning(this, tr("Sale failed"), error);
        return;
    }

    ReceiptDialog(m_db.saleDetail(saleId), this).exec();
    m_cart.clear();
    m_discount->setValue(0);
    refreshProducts();                          // stock numbers changed
    showMessage(tr("Sale #%1 completed.").arg(saleId), false);
    emit saleCompleted(saleId);
    m_scan->setFocus();
}

void CheckoutPage::updateTotals()
{
    m_subtotal->setText(Money::format(m_cart.subtotalCents()));
    m_discountLabel->setText(Money::format(-m_cart.discountCents()));
    m_tax->setText(Money::format(m_cart.taxCents()));
    m_total->setText(Money::format(m_cart.totalCents()));
    const bool has = !m_cart.isEmpty();
    m_pay->setEnabled(has);
    m_remove->setEnabled(has);
    m_void->setEnabled(has);
}

void CheckoutPage::showMessage(const QString &text, bool error)
{
    m_message->setStyleSheet(error ? "color: #c0392b;" : "color: #1e8449;");
    m_message->setText(text);
}
