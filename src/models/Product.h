#ifndef PRODUCT_H
#define PRODUCT_H

#include <QString>

// One item the supermarket sells. id == 0 means "not saved in the database yet".
struct Product
{
    int id = 0;
    QString barcode;
    QString name;
    QString category = QStringLiteral("General");
    qint64 priceCents = 0;
    int stock = 0;
    int lowStockThreshold = 5;

    bool isValid() const { return id > 0; }
    bool isLowStock() const { return stock <= lowStockThreshold; }
};

#endif // PRODUCT_H
