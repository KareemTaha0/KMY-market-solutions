#include "ui/CheckoutPage.h"
#include "ui_CheckoutPage.h"

#include "models/Money.h"
#include "ui/ReceiptDialog.h"

#include <QCompleter>
#include <QInputDialog>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <QStringListModel>
#include <QTableWidgetItem>
#include <QTimer>

namespace {
constexpr int ColIndex = 0;
constexpr int ColBarcode = 1;
constexpr int ColProduct = 2;
constexpr int ColUnitPrice = 3;
constexpr int ColQty = 4;
constexpr int ColDiscount = 5;
constexpr int ColLineTotal = 6;

// Table cells show plain numbers; the currency is shown on the totals.
QString plain(qint64 cents) { return QString::number(Money::toDouble(cents), 'f', 2); }
}

CheckoutPage::CheckoutPage(Database &db, const Database::User &user, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CheckoutPage)
    , m_db(db)
    , m_user(user)
{
    ui->setupUi(this);

    // Live search: while typing, a popup lists every product whose name, price or barcode
    // CONTAINS the typed letters (this is the search box from the MiniPOS checkout).
    m_suggestions = new QStringListModel(this);
    m_completer = new QCompleter(m_suggestions, this);
    m_completer->setCaseSensitivity(Qt::CaseInsensitive);
    m_completer->setFilterMode(Qt::MatchContains);
    m_completer->setMaxVisibleItems(10);
    ui->barcodeEdit->setCompleter(m_completer);

    // Discounts are a manager permission (rule carried over from MiniPOS).
    if (!m_user.isManager()) {
        ui->discountGroup->setEnabled(false);
        ui->discountGroup->setToolTip(tr("Only managers can apply discounts"));
    }

    setupConnections();
    refreshProducts();

    ui->stackedWidget->setCurrentIndex(0);
    ui->receiptButton->setEnabled(false);
    onCartSelectionChanged();           // start with the cart buttons disabled (nothing selected)
    refreshCartTable();
    refreshSummary();
    setStatus(tr("Ready. Scan an item to start a new sale."));
}

CheckoutPage::~CheckoutPage()
{
    delete ui;
}

void CheckoutPage::setupConnections()
{
    // Scan / add
    connect(ui->barcodeEdit, &QLineEdit::returnPressed, this, &CheckoutPage::onAddButtonClicked);
    connect(ui->addButton, &QPushButton::clicked, this, &CheckoutPage::onAddButtonClicked);
    connect(m_completer, QOverload<const QString &>::of(&QCompleter::activated),
            this, &CheckoutPage::onSuggestionChosen);

    // Cart manipulation
    connect(ui->increaseQtyButton, &QPushButton::clicked, this, &CheckoutPage::onIncreaseQtyClicked);
    connect(ui->decreaseQtyButton, &QPushButton::clicked, this, &CheckoutPage::onDecreaseQtyClicked);
    connect(ui->removeItemButton, &QPushButton::clicked, this, &CheckoutPage::onRemoveItemClicked);
    connect(ui->voidButton, &QPushButton::clicked, this, &CheckoutPage::onVoidButtonClicked);
    connect(ui->cartTable, &QTableWidget::itemSelectionChanged, this, &CheckoutPage::onCartSelectionChanged);

    // Discount
    connect(ui->applyDiscountButton, &QPushButton::clicked, this, &CheckoutPage::onApplyDiscountClicked);

    // Sale actions
    connect(ui->payButton, &QPushButton::clicked, this, &CheckoutPage::onPayButtonClicked);
    connect(ui->cancelSaleButton, &QPushButton::clicked, this, &CheckoutPage::onCancelSaleClicked);
    connect(ui->receiptButton, &QPushButton::clicked, this, &CheckoutPage::onReceiptButtonClicked);

    // Payment page
    connect(ui->cashRadio, &QRadioButton::toggled, this, &CheckoutPage::onCashRadioToggled);
    connect(ui->tenderedSpin, qOverload<double>(&QDoubleSpinBox::valueChanged),
            this, &CheckoutPage::onTenderedChanged);
    connect(ui->exactButton, &QPushButton::clicked, this, &CheckoutPage::onQuickCashClicked);
    connect(ui->cash50Button, &QPushButton::clicked, this, &CheckoutPage::onQuickCashClicked);
    connect(ui->cash100Button, &QPushButton::clicked, this, &CheckoutPage::onQuickCashClicked);
    connect(ui->cash200Button, &QPushButton::clicked, this, &CheckoutPage::onQuickCashClicked);
    connect(ui->cardLast4Edit, &QLineEdit::textChanged, this, [this] { updateConfirmPaymentState(); });
    connect(ui->backButton, &QPushButton::clicked, this, &CheckoutPage::onBackButtonClicked);
    connect(ui->confirmPaymentButton, &QPushButton::clicked, this, &CheckoutPage::onConfirmPaymentClicked);
}

void CheckoutPage::focusScanField()
{
    ui->barcodeEdit->setFocus();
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

// ------------------------------------------------------------------
// Page 0: Checkout - scanning & cart
// ------------------------------------------------------------------
void CheckoutPage::onAddButtonClicked()
{
    const QString text = ui->barcodeEdit->text().trimmed();
    if (text.isEmpty()) {
        setStatus(tr("Please scan or type a barcode or product name."), true);
        return;
    }

    // 1. exact barcode (what a scanner sends)
    Product product = m_db.productByBarcode(text);

    // 2. otherwise search by name / partial barcode
    if (!product.isValid()) {
        const QVector<Product> matches = m_db.allProducts(text);
        if (matches.isEmpty()) {
            setStatus(tr("No product found for \"%1\".").arg(text), true);
            ui->barcodeEdit->selectAll();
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
    ui->barcodeEdit->clear();
    ui->quantitySpin->setValue(1);
    ui->barcodeEdit->setFocus();
}

void CheckoutPage::onSuggestionChosen(const QString &entry)
{
    const int id = m_entryToId.value(entry, 0);
    if (id > 0)
        addToCart(m_db.productById(id));        // fresh price and stock from the database

    // The completer writes the chosen text into the box after this signal, so clear it afterwards.
    QTimer::singleShot(0, this, [this] {
        ui->barcodeEdit->clear();
        ui->quantitySpin->setValue(1);
        ui->barcodeEdit->setFocus();
    });
}

void CheckoutPage::addToCart(const Product &product)
{
    const int qty = ui->quantitySpin->value();
    switch (m_cart.addProduct(product, qty)) {
    case Cart::AddResult::Ok: {
        refreshCartTable();
        refreshSummary();
        // Select the row we just touched, otherwise +Qty/-Qty/Remove/Apply Discount
        // stay disabled (they require a selection) and look like dead buttons.
        const int row = rowOf(product.id);
        if (row >= 0)
            ui->cartTable->selectRow(row);
        onCartSelectionChanged();
        setStatus(tr("Added %1 x %2.").arg(qty).arg(product.name));
        break;
    }
    case Cart::AddResult::NotEnoughStock:
        setStatus(tr("Not enough stock for %1 (only %2 left).").arg(product.name).arg(product.stock), true);
        break;
    case Cart::AddResult::Invalid:
        setStatus(tr("Invalid product."), true);
        break;
    }
}

int CheckoutPage::rowOf(int productId) const
{
    const auto &lines = m_cart.lines();
    for (int i = 0; i < lines.size(); ++i)
        if (lines.at(i).product.id == productId)
            return i;
    return -1;
}

int CheckoutPage::selectedCartRow() const
{
    const auto selected = ui->cartTable->selectionModel()->selectedRows();
    return selected.isEmpty() ? -1 : selected.first().row();
}

void CheckoutPage::onCartSelectionChanged()
{
    const bool hasSelection = selectedCartRow() >= 0;
    ui->increaseQtyButton->setEnabled(hasSelection);
    ui->decreaseQtyButton->setEnabled(hasSelection);
    ui->removeItemButton->setEnabled(hasSelection);
    ui->applyDiscountButton->setEnabled(hasSelection);
}

void CheckoutPage::onIncreaseQtyClicked()
{
    const int row = selectedCartRow();
    if (row < 0)
        return;
    const Cart::Line &line = m_cart.lines().at(row);
    if (!m_cart.setQuantity(row, line.quantity + 1)) {
        setStatus(tr("Not enough stock for %1 (only %2 left).").arg(line.product.name).arg(line.product.stock), true);
        return;
    }
    refreshCartTable();
    refreshSummary();
    ui->cartTable->selectRow(row);
}

void CheckoutPage::onDecreaseQtyClicked()
{
    const int row = selectedCartRow();
    if (row < 0)
        return;
    if (m_cart.lines().at(row).quantity <= 1) {
        onRemoveItemClicked();
        return;
    }
    m_cart.setQuantity(row, m_cart.lines().at(row).quantity - 1);
    refreshCartTable();
    refreshSummary();
    ui->cartTable->selectRow(row);
}

void CheckoutPage::onRemoveItemClicked()
{
    const int row = selectedCartRow();
    if (row < 0)
        return;

    const QString name = m_cart.lines().at(row).product.name;
    m_cart.removeLine(row);
    refreshCartTable();
    refreshSummary();

    if (!m_cart.isEmpty())
        ui->cartTable->selectRow(qMin(row, m_cart.lines().size() - 1));
    onCartSelectionChanged();
    setStatus(tr("Removed %1.").arg(name));
}

void CheckoutPage::onVoidButtonClicked()
{
    if (m_cart.isEmpty()) {
        setStatus(tr("Nothing to void."), true);
        return;
    }
    const int last = m_cart.lines().size() - 1;
    const QString name = m_cart.lines().at(last).product.name;
    m_cart.removeLine(last);
    refreshCartTable();
    refreshSummary();
    onCartSelectionChanged();
    setStatus(tr("Voided last line: %1.").arg(name));
}

void CheckoutPage::onApplyDiscountClicked()
{
    const int row = selectedCartRow();
    if (row < 0) {
        setStatus(tr("Select a cart line to discount first."), true);
        return;
    }
    if (!m_user.isManager())
        return;

    const Cart::Line &line = m_cart.lines().at(row);
    const int type = ui->discountTypeCombo->currentIndex(); // 0 None, 1 %, 2 Fixed
    const double value = ui->discountValueSpin->value();

    qint64 cents = 0;
    if (type == 1)
        cents = Money::fromDouble(Money::toDouble(line.grossCents()) * (value / 100.0));
    else if (type == 2)
        cents = Money::fromDouble(value);

    m_cart.setLineDiscount(row, cents);         // the cart clamps it to the line's value
    refreshCartTable();
    refreshSummary();
    ui->cartTable->selectRow(row);
    setStatus(type == 0 ? tr("Discount removed from %1.").arg(line.product.name)
                        : tr("Discount applied to %1.").arg(line.product.name));
}

void CheckoutPage::refreshCartTable()
{
    const auto &lines = m_cart.lines();
    ui->cartTable->setRowCount(lines.size());

    for (int i = 0; i < lines.size(); ++i) {
        const Cart::Line &line = lines.at(i);

        auto setCell = [&](int col, const QString &text, Qt::Alignment align) {
            auto *item = new QTableWidgetItem(text);
            item->setTextAlignment(align | Qt::AlignVCenter);
            ui->cartTable->setItem(i, col, item);
        };

        setCell(ColIndex, QString::number(i + 1), Qt::AlignHCenter);
        setCell(ColBarcode, line.product.barcode, Qt::AlignLeft);
        setCell(ColProduct, line.product.name, Qt::AlignLeft);
        setCell(ColUnitPrice, plain(line.product.priceCents), Qt::AlignRight);
        setCell(ColQty, QString::number(line.quantity), Qt::AlignHCenter);
        setCell(ColDiscount, plain(qMin(line.discountCents, line.grossCents())), Qt::AlignRight);
        setCell(ColLineTotal, plain(line.netCents()), Qt::AlignRight);
    }
}

void CheckoutPage::refreshSummary()
{
    ui->itemsCountLabel->setText(QString::number(m_cart.itemCount()));
    ui->subtotalLabel->setText(Money::format(m_cart.subtotalCents()));
    ui->discountLabel->setText(Money::format(-m_cart.discountCents()));
    ui->taxLabel->setText(Money::format(m_cart.taxCents()));
    ui->totalValueLabel->setText(Money::format(m_cart.totalCents()));
    ui->payButton->setEnabled(!m_cart.isEmpty());
}

// ------------------------------------------------------------------
// Sale lifecycle
// ------------------------------------------------------------------
void CheckoutPage::onCancelSaleClicked()
{
    if (m_cart.isEmpty())
        return;
    if (QMessageBox::question(this, tr("Cancel Sale"), tr("Discard the current cart?")) == QMessageBox::Yes)
        clearSale();
}

void CheckoutPage::clearSale()
{
    m_cart.clear();
    ui->discountTypeCombo->setCurrentIndex(0);
    ui->discountValueSpin->setValue(0.0);
    refreshCartTable();
    refreshSummary();
    onCartSelectionChanged();
    setStatus(tr("Ready. Scan an item to start a new sale."));
}

void CheckoutPage::onReceiptButtonClicked()
{
    if (m_lastSaleId <= 0)
        return;
    const SaleDetail sale = m_db.saleDetail(m_lastSaleId);
    if (sale.id > 0)
        ReceiptDialog(sale, this).exec();
}

void CheckoutPage::setStatus(const QString &text, bool isError)
{
    ui->statusLabel->setText(text);
    ui->statusLabel->setStyleSheet(isError ? QStringLiteral("color: #b3261e; font-style: italic;")
                                           : QString());
}

void CheckoutPage::goToPage(int index)
{
    ui->stackedWidget->setCurrentIndex(index);
}

// ------------------------------------------------------------------
// Page 1: Payment
// ------------------------------------------------------------------
void CheckoutPage::onPayButtonClicked()
{
    if (m_cart.isEmpty())
        return;

    m_dueCents = m_cart.totalCents();
    ui->payDueValueLabel->setText(Money::format(m_dueCents));
    ui->tenderedSpin->setValue(0.0);
    ui->changeValueLabel->setText(Money::format(0));
    ui->cardLast4Edit->clear();
    ui->paymentErrorLabel->clear();
    ui->cashRadio->setChecked(true);

    updateConfirmPaymentState();
    goToPage(1);
    ui->tenderedSpin->setFocus();
}

void CheckoutPage::onBackButtonClicked()
{
    goToPage(0);
    ui->barcodeEdit->setFocus();
}

void CheckoutPage::onCashRadioToggled(bool checked)
{
    ui->cashGroup->setEnabled(checked);
    ui->cardGroup->setEnabled(!checked);
    ui->paymentErrorLabel->clear();
    updateConfirmPaymentState();
}

void CheckoutPage::onTenderedChanged(double value)
{
    const qint64 tendered = Money::fromDouble(value);
    ui->changeValueLabel->setText(Money::format(qMax<qint64>(0, tendered - m_dueCents)));
    updateConfirmPaymentState();
}

void CheckoutPage::onQuickCashClicked()
{
    auto *button = qobject_cast<QPushButton *>(sender());
    if (!button)
        return;

    double amount = Money::toDouble(m_dueCents);   // exactButton
    if (button == ui->cash50Button) amount = 50.0;
    else if (button == ui->cash100Button) amount = 100.0;
    else if (button == ui->cash200Button) amount = 200.0;

    ui->tenderedSpin->setValue(amount);
}

bool CheckoutPage::cardDigitsValid() const
{
    static const QRegularExpression fourDigits(QStringLiteral("^\\d{4}$"));
    return fourDigits.match(ui->cardLast4Edit->text().trimmed()).hasMatch();
}

void CheckoutPage::updateConfirmPaymentState()
{
    const bool ok = ui->cashRadio->isChecked()
        ? Money::fromDouble(ui->tenderedSpin->value()) >= m_dueCents
        : cardDigitsValid();
    ui->confirmPaymentButton->setEnabled(ok);
}

void CheckoutPage::onConfirmPaymentClicked()
{
    const bool cash = ui->cashRadio->isChecked();
    qint64 tendered = m_dueCents;
    QString method;

    if (cash) {
        tendered = Money::fromDouble(ui->tenderedSpin->value());
        if (tendered < m_dueCents) {
            ui->paymentErrorLabel->setText(tr("Amount received is less than the amount due."));
            return;
        }
        method = QStringLiteral("Cash");
    } else {
        if (!cardDigitsValid()) {
            ui->paymentErrorLabel->setText(tr("Enter the last 4 digits of the card."));
            return;
        }
        method = QStringLiteral("Card ****%1").arg(ui->cardLast4Edit->text().trimmed());   // card is simulated
    }

    QString error;
    const int saleId = m_db.recordSale(m_cart, m_user.id, tendered, method, &error);
    if (saleId < 0) {
        // Nothing was saved (e.g. someone else sold the last unit). Stay on this screen.
        ui->paymentErrorLabel->setText(error);
        QMessageBox::warning(this, tr("Sale failed"), error);
        refreshProducts();
        return;
    }

    m_lastSaleId = saleId;
    ui->receiptButton->setEnabled(true);
    ReceiptDialog(m_db.saleDetail(saleId), this).exec();

    clearSale();
    goToPage(0);
    refreshProducts();                          // stock numbers changed
    setStatus(tr("Sale #%1 completed.").arg(saleId));
    emit saleCompleted(saleId);
    ui->barcodeEdit->setFocus();
}
