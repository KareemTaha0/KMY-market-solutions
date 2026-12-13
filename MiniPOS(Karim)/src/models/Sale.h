#ifndef SALE_H
#define SALE_H

#include <QDateTime>
#include <QString>
#include <QVector>

// Plain data structures returned by the database for receipts and reports.

struct SaleLine
{
    QString name;
    int quantity = 0;
    qint64 unitPriceCents = 0;
    qint64 totalCents() const { return unitPriceCents * quantity; }
};

struct SaleRow // one line in the sales-history table
{
    int id = 0;
    QDateTime createdAt;
    QString cashier;
    qint64 totalCents = 0;
};

struct SaleDetail // everything needed to print a receipt
{
    int id = 0;
    QDateTime createdAt;
    QString cashier;
    QString method;
    QVector<SaleLine> lines;
    qint64 subtotalCents = 0;
    qint64 discountCents = 0;
    qint64 taxCents = 0;
    qint64 totalCents = 0;
    qint64 tenderedCents = 0;
    int discountPercent = 0;
    int taxPercent = 0;
    qint64 changeCents() const { return tenderedCents - totalCents; }
};

struct DailySummary // totals for a date range
{
    int salesCount = 0;
    int itemsSold = 0;
    qint64 revenueCents = 0;
    qint64 taxCents = 0;
    qint64 averageCents() const { return salesCount ? revenueCents / salesCount : 0; }
};

struct TopSeller
{
    QString name;
    int quantity = 0;
    qint64 revenueCents = 0;
};

#endif // SALE_H
