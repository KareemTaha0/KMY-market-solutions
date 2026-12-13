#ifndef RECEIPT_H
#define RECEIPT_H

#include "models/Sale.h"
#include <QString>

namespace Receipt {
// Plain-text, fixed-width (40 columns) receipt, ready to show or save.
QString format(const SaleDetail &sale, const QString &storeName = QStringLiteral("K MARKET YALLA"));
}

#endif // RECEIPT_H
