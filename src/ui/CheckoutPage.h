#ifndef CHECKOUTPAGE_H
#define CHECKOUTPAGE_H

#include "db/Database.h"
#include "models/Cart.h"

#include <QHash>
#include <QWidget>

class QCompleter;
class QStringListModel;

QT_BEGIN_NAMESPACE
namespace Ui {
class CheckoutPage;
}
QT_END_NAMESPACE

// Checkout tab: scan/search -> cart -> payment screen -> receipt.
// Layout comes from CheckoutPage.ui; products, stock and sales live in the Database.
class CheckoutPage : public QWidget
{
    Q_OBJECT

public:
    CheckoutPage(Database &db, const Database::User &user, QWidget *parent = nullptr);
    ~CheckoutPage() override;

    void focusScanField();
    void refreshProducts();             // reload the search suggestions (prices / stock changed)

signals:
    void saleCompleted(int saleId);

private slots:
    // ---- Page 0: Checkout ----
    void onAddButtonClicked();
    void onSuggestionChosen(const QString &entry);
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
    void onBackButtonClicked();
    void onConfirmPaymentClicked();

private:
    void setupConnections();
    void addToCart(const Product &product);
    int rowOf(int productId) const;
    int selectedCartRow() const;
    void refreshCartTable();
    void refreshSummary();
    void clearSale();
    void goToPage(int index);
    void setStatus(const QString &text, bool isError = false);
    void updateConfirmPaymentState();
    bool cardDigitsValid() const;

    Ui::CheckoutPage *ui;
    Database &m_db;
    Database::User m_user;
    Cart m_cart;
    qint64 m_dueCents = 0;              // total of the sale being paid
    int m_lastSaleId = 0;

    QStringListModel *m_suggestions;
    QCompleter *m_completer;
    QHash<QString, int> m_entryToId;    // suggestion text -> product id
};

#endif // CHECKOUTPAGE_H
