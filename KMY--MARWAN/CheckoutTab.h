#ifndef CHECKOUTTAB_H
#define CHECKOUTTAB_H

#include <QWidget>
#include <QMap>
#include <QVector>
#include <QString>

namespace Ui {
class CheckoutTab;
}

// --- Simple in-memory product catalog entry ---------------------------
// Replace setupProductDatabase() with a real lookup (SQLite/REST/file)
// once you have one; the rest of the class only depends on this struct.
struct Product
{
    QString barcode;
    QString name;
    double price = 0.0;
};

// --- One line in the shopping cart -------------------------------------
struct CartLine
{
    QString barcode;
    QString name;
    double unitPrice = 0.0;
    int qty = 0;
    double discount = 0.0; // fixed EGP amount taken off this line

    double subtotal() const { return unitPrice * qty; }
    double lineTotal() const { return subtotal() - discount < 0 ? 0.0 : subtotal() - discount; }
};

class CheckoutTab : public QWidget
{
    Q_OBJECT

public:
    explicit CheckoutTab(QWidget *parent = nullptr);
    ~CheckoutTab();

private slots:
    // ---- Page 0: Checkout ----
    void onAddButtonClicked();
    void onIncreaseQtyClicked();
    void onDecreaseQtyClicked();
    void onRemoveItemClicked();
    void onVoidButtonClicked();
    void onApplyDiscountClicked();
    void onPayButtonClicked();
    void onCancelSaleClicked();
    void onReceiptButtonClicked();
    void onCartSelectionChanged();

    // ---- Page 1: Payment ----
    void onCashRadioToggled(bool checked);
    void onTenderedChanged(double value);
    void onQuickCashClicked();
    void onCardLast4Changed(const QString &text);
    void onBackButtonClicked();
    void onConfirmPaymentClicked();

private:
    void setupProductDatabase();
    void setupConnections();

    void refreshCartTable();
    void refreshSummary();
    void clearSale();
    void goToPage(int index);
    void setStatus(const QString &text, bool isError = false);
    void updateConfirmPaymentState();

    int selectedCartRow() const;
    double computeSubtotal() const;
    double computeDiscountTotal() const;
    double computeTax(double taxableAmount) const;
    double computeTotal() const;

    Ui::CheckoutTab *ui;

    QMap<QString, Product> m_products; // barcode -> product
    QVector<CartLine> m_cart;
    QString m_lastReceiptText;

    static constexpr double kTaxRate = 0.14; // 14% VAT – غيّرها لو مختلفة عندك
};

#endif // CHECKOUTTAB_H
