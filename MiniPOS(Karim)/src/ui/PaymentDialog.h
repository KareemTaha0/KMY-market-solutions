#ifndef PAYMENTDIALOG_H
#define PAYMENTDIALOG_H

#include <QDialog>

class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QPushButton;

// Asks how the customer pays and, for cash, how much they hand over.
class PaymentDialog : public QDialog
{
    Q_OBJECT
public:
    explicit PaymentDialog(qint64 totalCents, QWidget *parent = nullptr);
    qint64 tenderedCents() const;
    QString method() const;

private slots:
    void refresh();

private:
    qint64 m_total;
    QComboBox *m_method;
    QDoubleSpinBox *m_tendered;
    QLabel *m_change;
    QPushButton *m_ok;
};

#endif // PAYMENTDIALOG_H
