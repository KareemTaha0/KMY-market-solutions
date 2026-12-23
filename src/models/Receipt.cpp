#include "models/Receipt.h"
#include "models/Money.h"

namespace {
constexpr int kWidth = 40;

QString centered(const QString &s)
{
    return QString(qMax(0, (kWidth - s.size()) / 2), QLatin1Char(' ')) + s;
}

// "left ........ right" on one line; the left text is cut if it does not fit.
QString row(const QString &left, const QString &right)
{
    QString l = left;
    if (l.size() + right.size() + 1 > kWidth)
        l = l.left(kWidth - right.size() - 1);
    return l.leftJustified(kWidth - right.size()) + right;
}
} // namespace

QString Receipt::format(const SaleDetail &s, const QString &storeName)
{
    const QString rule(kWidth, QLatin1Char('-'));
    QStringList out;
    out << centered(storeName)
        << centered(QStringLiteral("Thank you for shopping with us"))
        << rule
        << row(QStringLiteral("Receipt #%1").arg(s.id), s.createdAt.toString("yyyy-MM-dd HH:mm"))
        << row(QStringLiteral("Cashier: %1").arg(s.cashier), s.method)
        << rule;

    for (const SaleLine &l : s.lines) {
        out << row(QStringLiteral("%1 x %2").arg(l.quantity).arg(l.name), Money::format(l.grossCents()));
        if (l.quantity > 1)
            out << QStringLiteral("    @ %1 each").arg(Money::format(l.unitPriceCents));
        if (l.discountCents > 0)
            out << row(QStringLiteral("    line discount"), Money::format(-l.discountCents));
    }

    out << rule << row(QStringLiteral("Subtotal"), Money::format(s.subtotalCents));
    if (s.discountCents > 0)
        out << row(s.discountPercent > 0 ? QStringLiteral("Discount (%1%)").arg(s.discountPercent)
                                         : QStringLiteral("Discount"),
                   Money::format(-s.discountCents));
    out << row(QStringLiteral("VAT (%1%)").arg(s.taxPercent), Money::format(s.taxCents))
        << rule << row(QStringLiteral("TOTAL"), Money::format(s.totalCents))
        << row(QStringLiteral("Paid"), Money::format(s.tenderedCents))
        << row(QStringLiteral("Change"), Money::format(s.changeCents()))
        << rule << centered(QStringLiteral("Goods sold are not refundable"));
    return out.join('\n') + '\n';
}
