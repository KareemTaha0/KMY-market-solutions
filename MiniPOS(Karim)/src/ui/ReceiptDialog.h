#ifndef RECEIPTDIALOG_H
#define RECEIPTDIALOG_H

#include "models/Sale.h"
#include <QDialog>

class ReceiptDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ReceiptDialog(const SaleDetail &sale, QWidget *parent = nullptr);

private slots:
    void saveToFile();

private:
    SaleDetail m_sale;
    QString m_text;
};

#endif // RECEIPTDIALOG_H
