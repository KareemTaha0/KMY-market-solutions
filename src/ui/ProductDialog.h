#ifndef PRODUCTDIALOG_H
#define PRODUCTDIALOG_H

#include "models/Product.h"
#include <QDialog>
#include <QStringList>

class QComboBox;
class QDoubleSpinBox;
class QLineEdit;
class QSpinBox;

// Form used for both "Add product" and "Edit product".
class ProductDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ProductDialog(const Product &initial = Product(), const QStringList &knownCategories = {},
                           QWidget *parent = nullptr);
    Product product() const;

public slots:
    void accept() override;     // validates the form first

private:
    Product m_product;
    QLineEdit *m_barcode;
    QLineEdit *m_name;
    QComboBox *m_category;
    QDoubleSpinBox *m_price;
    QSpinBox *m_stock;
    QSpinBox *m_threshold;
};

#endif // PRODUCTDIALOG_H
