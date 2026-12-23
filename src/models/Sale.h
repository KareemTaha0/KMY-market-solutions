#ifndef SALE_H
#define SALE_H

#include <QDate>
#include <QDateTime>
#include <QString>
#include <QVector>

// Plain data structures returned by the database for receipts and reports.

struct SaleLine
{
    QString name;
    int quantity = 0;
    qint64 unitPriceCents = 0;
    qint64 discountCents = 0;   // fixed amount taken off this line (manager discount)
    qint64 grossCents() const { return unitPriceCents * quantity; }
    qint64 totalCents() const { return qMax<qint64>(0, grossCents() - discountCents); }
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

struct SaleReportRow // one sale with its item count, for the Reports tab
{
    int id = 0;
    QDateTime createdAt;
    QString cashier;
    int itemCount = 0;
    qint64 totalCents = 0;
};

struct ProductSalesRow // units and net revenue of one product on one day
{
    QString name;
    QString category;
    QDate date;
    int units = 0;
    qint64 revenueCents = 0;   // after line discounts, before VAT
};

struct TopSeller
{
    QString name;
    int quantity = 0;
    qint64 revenueCents = 0;
};

#endif // SALE_H
