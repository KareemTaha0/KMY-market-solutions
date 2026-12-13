#ifndef CHECKOUTPAGE_H
#define CHECKOUTPAGE_H

#include "db/Database.h"
#include "models/Cart.h"
#include <QHash>
#include <QWidget>

class QCompleter;
class QLabel;
class QLineEdit;
class QPushButton;
class QSpinBox;
class QStringListModel;
class QTableView;

class CheckoutPage : public QWidget
{
    Q_OBJECT
public:
    CheckoutPage(Database &db, const Database::User &user, QWidget *parent = nullptr);
    void focusScanField();
    void refreshProducts();             // reload the search suggestions from the database

signals:
    void saleCompleted(int saleId);

private slots:
    void onScan();
    void onSuggestionChosen(const QString &entry);
    void onRemove();
    void onVoid();
    void onPay();
    void updateTotals();

private:
    void addToCart(const Product &product);
    void showMessage(const QString &text, bool error);

    Database &m_db;
    Database::User m_user;
    Cart m_cart;

    QLineEdit *m_scan;
    QCompleter *m_completer;
    QStringListModel *m_suggestions;
    QHash<QString, int> m_entryToId;    // suggestion text -> product id
    QSpinBox *m_qty;
    QTableView *m_table;
    QSpinBox *m_discount;
    QLabel *m_subtotal;
    QLabel *m_discountLabel;
    QLabel *m_tax;
    QLabel *m_total;
    QLabel *m_message;
    QPushButton *m_pay;
    QPushButton *m_remove;
    QPushButton *m_void;
};

#endif // CHECKOUTPAGE_H
