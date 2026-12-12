#include "CheckoutTab.h"
#include "ui_CheckoutTab.h"

#include <QMessageBox>
#include <QTableWidgetItem>
#include <QPushButton>
#include <QStringList>
#include <algorithm>

namespace {
constexpr int ColIndex = 0;
constexpr int ColBarcode = 1;
constexpr int ColProduct = 2;
constexpr int ColUnitPrice = 3;
constexpr int ColQty = 4;
constexpr int ColDiscount = 5;
constexpr int ColLineTotal = 6;

QString money(double v) { return QString::number(v, 'f', 2); }
}

CheckoutTab::CheckoutTab(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CheckoutTab)
{
    ui->setupUi(this);

    setupProductDatabase();
    setupConnections();

    ui->stackedWidget->setCurrentIndex(0);
    onCartSelectionChanged(); // start with cart buttons disabled (nothing selected)

    refreshCartTable();
    refreshSummary();
    setStatus(tr("Ready. Scan an item to start a new sale."));
}

CheckoutTab::~CheckoutTab()
{
    delete ui;
}

// ------------------------------------------------------------------
// Setup
// ------------------------------------------------------------------
void CheckoutTab::setupProductDatabase()
{
    // TODO: استبدل القايمة دي بقراءة حقيقية من قاعدة بيانات/ملف.
    const QVector<Product> samples = {
        {"1001", "Water 1.5L", 10.00},
        {"1002", "White Bread", 15.50},
        {"1003", "Milk 1L", 28.00},
        {"1004", "Eggs (30)", 95.00},
        {"1005", "Rice 1kg", 42.00},
        {"1006", "Cooking Oil 1L", 110.00},
        {"1007", "Sugar 1kg", 38.00},
        {"1008", "Tea 100 bags", 65.00},
    };
    for (const Product &p : samples)
        m_products.insert(p.barcode, p);
}

void CheckoutTab::setupConnections()
{
    // Scan / add
    connect(ui->barcodeEdit, &QLineEdit::returnPressed, this, &CheckoutTab::onAddButtonClicked);
    connect(ui->addButton, &QPushButton::clicked, this, &CheckoutTab::onAddButtonClicked);

    // Cart manipulation
    connect(ui->increaseQtyButton, &QPushButton::clicked, this, &CheckoutTab::onIncreaseQtyClicked);
    connect(ui->decreaseQtyButton, &QPushButton::clicked, this, &CheckoutTab::onDecreaseQtyClicked);
    connect(ui->removeItemButton, &QPushButton::clicked, this, &CheckoutTab::onRemoveItemClicked);
    connect(ui->voidButton, &QPushButton::clicked, this, &CheckoutTab::onVoidButtonClicked);
    connect(ui->cartTable, &QTableWidget::itemSelectionChanged, this, &CheckoutTab::onCartSelectionChanged);

    // Discount
    connect(ui->applyDiscountButton, &QPushButton::clicked, this, &CheckoutTab::onApplyDiscountClicked);

    // Sale actions
    connect(ui->payButton, &QPushButton::clicked, this, &CheckoutTab::onPayButtonClicked);
    connect(ui->cancelSaleButton, &QPushButton::clicked, this, &CheckoutTab::onCancelSaleClicked);
    connect(ui->receiptButton, &QPushButton::clicked, this, &CheckoutTab::onReceiptButtonClicked);

    // Payment page
    connect(ui->cashRadio, &QRadioButton::toggled, this, &CheckoutTab::onCashRadioToggled);
    connect(ui->tenderedSpin, qOverload<double>(&QDoubleSpinBox::valueChanged),
            this, &CheckoutTab::onTenderedChanged);
    connect(ui->exactButton, &QPushButton::clicked, this, &CheckoutTab::onQuickCashClicked);
    connect(ui->cash50Button, &QPushButton::clicked, this, &CheckoutTab::onQuickCashClicked);
    connect(ui->cash100Button, &QPushButton::clicked, this, &CheckoutTab::onQuickCashClicked);
    connect(ui->cash200Button, &QPushButton::clicked, this, &CheckoutTab::onQuickCashClicked);
    connect(ui->cardLast4Edit, &QLineEdit::textChanged, this, &CheckoutTab::onCardLast4Changed);
    connect(ui->backButton, &QPushButton::clicked, this, &CheckoutTab::onBackButtonClicked);
    connect(ui->confirmPaymentButton, &QPushButton::clicked, this, &CheckoutTab::onConfirmPaymentClicked);
}

// ------------------------------------------------------------------
// Page 0: Checkout — scanning & cart
// ------------------------------------------------------------------
void CheckoutTab::onAddButtonClicked()
{
    const QString barcode = ui->barcodeEdit->text().trimmed();
    if (barcode.isEmpty()) {
        setStatus(tr("Please scan or type a barcode."), true);
        return;
    }

    if (!m_products.contains(barcode)) {
        setStatus(tr("Unknown barcode: %1").arg(barcode), true);
        ui->barcodeEdit->selectAll();
        return;
    }

    const Product product = m_products.value(barcode);
    const int qty = ui->quantitySpin->value();

    // Same barcode scanned twice -> bump quantity instead of a duplicate row.
    int affectedRow = -1;
    for (int i = 0; i < m_cart.size(); ++i) {
        if (m_cart[i].barcode == barcode) {
            m_cart[i].qty += qty;
            affectedRow = i;
            break;
        }
    }
    if (affectedRow < 0) {
        CartLine line;
        line.barcode = barcode;
        line.name = product.name;
        line.unitPrice = product.price;
        line.qty = qty;
        m_cart.append(line);
        affectedRow = m_cart.size() - 1;
    }

    refreshCartTable();
    refreshSummary();

    // Select the row we just touched, otherwise +Qty/-Qty/Remove/Apply Discount
    // stay disabled (they require a selection) and look like dead buttons.
    ui->cartTable->selectRow(affectedRow);
    onCartSelectionChanged();

    setStatus(tr("Added %1 x %2.").arg(qty).arg(product.name));

    ui->barcodeEdit->clear();
    ui->quantitySpin->setValue(1);
    ui->barcodeEdit->setFocus();
}

int CheckoutTab::selectedCartRow() const
{
    const auto selected = ui->cartTable->selectionModel()->selectedRows();
    if (selected.isEmpty())
        return -1;
    return selected.first().row();
}

void CheckoutTab::onCartSelectionChanged()
{
    const bool hasSelection = selectedCartRow() >= 0;
    ui->increaseQtyButton->setEnabled(hasSelection);
    ui->decreaseQtyButton->setEnabled(hasSelection);
    ui->removeItemButton->setEnabled(hasSelection);
    ui->applyDiscountButton->setEnabled(hasSelection);
}

void CheckoutTab::onIncreaseQtyClicked()
{
    const int row = selectedCartRow();
    if (row < 0) return;
    m_cart[row].qty += 1;
    refreshCartTable();
    refreshSummary();
    ui->cartTable->selectRow(row);
}

void CheckoutTab::onDecreaseQtyClicked()
{
    const int row = selectedCartRow();
    if (row < 0) return;

    if (m_cart[row].qty <= 1) {
        onRemoveItemClicked();
        return;
    }
    m_cart[row].qty -= 1;
    refreshCartTable();
    refreshSummary();
    ui->cartTable->selectRow(row);
}

void CheckoutTab::onRemoveItemClicked()
{
    const int row = selectedCartRow();
    if (row < 0) return;

    const QString name = m_cart[row].name;
    m_cart.remove(row);
    refreshCartTable();
    refreshSummary();

    if (!m_cart.isEmpty()) {
        const int nextRow = qMin(row, m_cart.size() - 1);
        ui->cartTable->selectRow(nextRow);
    }
    onCartSelectionChanged();

    setStatus(tr("Removed %1.").arg(name));
}

void CheckoutTab::onVoidButtonClicked()
{
    if (m_cart.isEmpty()) {
        setStatus(tr("Nothing to void."), true);
        return;
    }
    const QString name = m_cart.last().name;
    m_cart.removeLast();
    refreshCartTable();
    refreshSummary();
    setStatus(tr("Voided last line: %1.").arg(name));
}

void CheckoutTab::onApplyDiscountClicked()
{
    const int row = selectedCartRow();
    if (row < 0) {
        setStatus(tr("Select a cart line to discount first."), true);
        return;
    }

    CartLine &line = m_cart[row];
    const int type = ui->discountTypeCombo->currentIndex(); // 0 None, 1 %, 2 Fixed
    const double value = ui->discountValueSpin->value();
    const double lineSubtotal = line.subtotal();

    double discount = 0.0;
    if (type == 1)
        discount = lineSubtotal * (value / 100.0);
    else if (type == 2)
        discount = value;

    discount = std::clamp(discount, 0.0, lineSubtotal);

    line.discount = discount;
    refreshCartTable();
    refreshSummary();
    ui->cartTable->selectRow(row);
    setStatus(tr("Discount applied to %1.").arg(line.name));
}

void CheckoutTab::refreshCartTable()
{
    ui->cartTable->setRowCount(m_cart.size());

    for (int i = 0; i < m_cart.size(); ++i) {
        const CartLine &line = m_cart.at(i);

        auto setCell = [&](int col, const QString &text, Qt::Alignment align) {
            auto *item = new QTableWidgetItem(text);
            item->setTextAlignment(align | Qt::AlignVCenter);
            ui->cartTable->setItem(i, col, item);
        };

        setCell(ColIndex, QString::number(i + 1), Qt::AlignHCenter);
        setCell(ColBarcode, line.barcode, Qt::AlignLeft);
        setCell(ColProduct, line.name, Qt::AlignLeft);
        setCell(ColUnitPrice, money(line.unitPrice), Qt::AlignRight);
        setCell(ColQty, QString::number(line.qty), Qt::AlignHCenter);
        setCell(ColDiscount, money(line.discount), Qt::AlignRight);
        setCell(ColLineTotal, money(line.lineTotal()), Qt::AlignRight);
    }
}

// ------------------------------------------------------------------
// Totals
// ------------------------------------------------------------------
double CheckoutTab::computeSubtotal() const
{
    double sum = 0.0;
    for (const CartLine &line : m_cart)
        sum += line.subtotal();
    return sum;
}

double CheckoutTab::computeDiscountTotal() const
{
    double sum = 0.0;
    for (const CartLine &line : m_cart)
        sum += line.discount;
    return sum;
}

double CheckoutTab::computeTax(double taxableAmount) const
{
    return std::max(0.0, taxableAmount) * kTaxRate;
}

double CheckoutTab::computeTotal() const
{
    const double subtotal = computeSubtotal();
    const double discount = computeDiscountTotal();
    const double taxable = subtotal - discount;
    const double tax = computeTax(taxable);
    return std::max(0.0, taxable + tax);
}

void CheckoutTab::refreshSummary()
{
    int itemCount = 0;
    for (const CartLine &line : m_cart)
        itemCount += line.qty;

    const double subtotal = computeSubtotal();
    const double discount = computeDiscountTotal();
    const double tax = computeTax(subtotal - discount);
    const double total = computeTotal();

    ui->itemsCountLabel->setText(QString::number(itemCount));
    ui->subtotalLabel->setText(money(subtotal));
    ui->discountLabel->setText(QStringLiteral("- %1").arg(money(discount)));
    ui->taxLabel->setText(money(tax));
    ui->totalValueLabel->setText(money(total));

    ui->payButton->setEnabled(!m_cart.isEmpty());
}

// ------------------------------------------------------------------
// Sale lifecycle
// ------------------------------------------------------------------
void CheckoutTab::onCancelSaleClicked()
{
    if (m_cart.isEmpty())
        return;

    const auto reply = QMessageBox::question(this, tr("Cancel Sale"),
                                               tr("Discard the current cart?"));
    if (reply == QMessageBox::Yes)
        clearSale();
}

void CheckoutTab::clearSale()
{
    m_cart.clear();
    ui->discountTypeCombo->setCurrentIndex(0);
    ui->discountValueSpin->setValue(0.0);
    refreshCartTable();
    refreshSummary();
    onCartSelectionChanged();
    setStatus(tr("Ready. Scan an item to start a new sale."));
}

void CheckoutTab::onReceiptButtonClicked()
{
    if (m_lastReceiptText.isEmpty())
        return;
    QMessageBox::information(this, tr("Last Receipt"), m_lastReceiptText);
}

void CheckoutTab::setStatus(const QString &text, bool isError)
{
    ui->statusLabel->setText(text);
    ui->statusLabel->setStyleSheet(isError ? QStringLiteral("color: #b3261e; font-style: italic;")
                                            : QString());
}

void CheckoutTab::goToPage(int index)
{
    ui->stackedWidget->setCurrentIndex(index);
}

// ------------------------------------------------------------------
// Page 1: Payment
// ------------------------------------------------------------------
void CheckoutTab::onPayButtonClicked()
{
    if (m_cart.isEmpty())
        return;

    ui->payDueValueLabel->setText(money(computeTotal()));
    ui->tenderedSpin->setValue(0.0);
    ui->changeValueLabel->setText(money(0.0));
    ui->cardLast4Edit->clear();
    ui->paymentErrorLabel->clear();
    ui->cashRadio->setChecked(true);

    updateConfirmPaymentState();
    goToPage(1);
}

void CheckoutTab::onBackButtonClicked()
{
    goToPage(0);
}

void CheckoutTab::onCashRadioToggled(bool checked)
{
    ui->cashGroup->setEnabled(checked);
    ui->cardGroup->setEnabled(!checked);
    ui->paymentErrorLabel->clear();
    updateConfirmPaymentState();
}

void CheckoutTab::onTenderedChanged(double value)
{
    const double due = ui->payDueValueLabel->text().toDouble();
    ui->changeValueLabel->setText(money(std::max(0.0, value - due)));
    updateConfirmPaymentState();
}

void CheckoutTab::onQuickCashClicked()
{
    auto *button = qobject_cast<QPushButton *>(sender());
    if (!button)
        return;

    const double due = ui->payDueValueLabel->text().toDouble();
    double amount = due; // exactButton
    if (button == ui->cash50Button) amount = 50.0;
    else if (button == ui->cash100Button) amount = 100.0;
    else if (button == ui->cash200Button) amount = 200.0;

    ui->tenderedSpin->setValue(amount);
}

void CheckoutTab::onCardLast4Changed(const QString &)
{
    updateConfirmPaymentState();
}

void CheckoutTab::updateConfirmPaymentState()
{
    const double due = ui->payDueValueLabel->text().toDouble();
    bool ok;

    if (ui->cashRadio->isChecked())
        ok = ui->tenderedSpin->value() >= due;
    else
        ok = ui->cardLast4Edit->text().trimmed().length() == 4;

    ui->confirmPaymentButton->setEnabled(ok);
}

void CheckoutTab::onConfirmPaymentClicked()
{
    const double due = ui->payDueValueLabel->text().toDouble();

    if (ui->cashRadio->isChecked()) {
        if (ui->tenderedSpin->value() < due) {
            ui->paymentErrorLabel->setText(tr("Amount received is less than the amount due."));
            return;
        }
    } else if (ui->cardLast4Edit->text().trimmed().length() != 4) {
        ui->paymentErrorLabel->setText(tr("Enter the last 4 digits of the card."));
        return;
    }

    QStringList lines;
    lines << tr("--- RECEIPT ---");
    for (const CartLine &line : m_cart) {
        lines << QStringLiteral("%1 x %2 @ %3 = %4")
                     .arg(line.qty)
                     .arg(line.name)
                     .arg(money(line.unitPrice))
                     .arg(money(line.lineTotal()));
    }
    lines << QStringLiteral("Subtotal: %1").arg(money(computeSubtotal()));
    lines << QStringLiteral("Discount: -%1").arg(money(computeDiscountTotal()));
    lines << QStringLiteral("Tax: %1").arg(money(computeTax(computeSubtotal() - computeDiscountTotal())));
    lines << QStringLiteral("TOTAL: %1").arg(money(due));

    if (ui->cashRadio->isChecked()) {
        lines << QStringLiteral("Paid (cash): %1").arg(money(ui->tenderedSpin->value()));
        lines << QStringLiteral("Change: %1").arg(ui->changeValueLabel->text());
    } else {
        lines << QStringLiteral("Paid (card ****%1)").arg(ui->cardLast4Edit->text());
    }

    m_lastReceiptText = lines.join('\n');
    ui->receiptButton->setEnabled(true);

    QMessageBox::information(this, tr("Payment Complete"), tr("Payment confirmed. Thank you!"));

    clearSale();
    goToPage(0);
}
