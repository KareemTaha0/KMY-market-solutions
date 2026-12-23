#ifndef MONEY_H
#define MONEY_H

#include <QString>
#include <QtGlobal>

// All prices are stored as integer "cents" (piastres) to avoid floating-point
// rounding errors. 38.50 EGP is stored as 3850.
namespace Money {

inline qint64 fromDouble(double value) { return qRound64(value * 100.0); }
inline double toDouble(qint64 cents) { return static_cast<double>(cents) / 100.0; }

inline QString format(qint64 cents, const QString &currency = QStringLiteral("EGP"))
{
    const bool negative = cents < 0;
    const qint64 abs = negative ? -cents : cents;
    return QStringLiteral("%1%2.%3 %4")
        .arg(negative ? "-" : "")
        .arg(abs / 100)
        .arg(abs % 100, 2, 10, QLatin1Char('0'))
        .arg(currency);
}

// Integer percentage with rounding to the nearest cent (non-negative values).
inline qint64 percentOf(qint64 cents, int percent) { return (cents * percent + 50) / 100; }

} // namespace Money

#endif // MONEY_H
