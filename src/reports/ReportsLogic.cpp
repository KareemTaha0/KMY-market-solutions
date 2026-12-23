#include "reports/ReportsLogic.h"

#include <QMap>

#include <algorithm>
#include <cmath>

namespace Reports {

ReportsLogic::ReportsLogic() = default;

void ReportsLogic::setSalesData(const QVector<SaleRecord> &sales)
{
    sales_ = sales;
}

void ReportsLogic::setProductSalesData(const QVector<ProductSaleRecord> &productSales)
{
    productEntries_ = productSales;
}

SalesReport ReportsLogic::salesReport(const QDate &from, const QDate &to,
                                      const QString &groupBy) const
{
    SalesReport report;
    if (!from.isValid() || !to.isValid() || from > to)
        return report;

    QMap<QDate, double> groupedSales;
    QDate dailyStart = from;
    if (groupBy == QStringLiteral("Day") && from.daysTo(to) > 364)
        dailyStart = to.addDays(-364);

    if (groupBy == QStringLiteral("Day")) {
        for (QDate date = dailyStart; date <= to; date = date.addDays(1))
            groupedSales.insert(date, 0.0);
    }

    for (const SaleRecord &sale : sales_) {
        if (sale.date < from || sale.date > to)
            continue;

        report.totalSales += sale.total;
        ++report.orderCount;
        report.allSales.append(sale);

        QDate key = sale.date;
        if (groupBy == QStringLiteral("Week"))
            key = sale.date.addDays(1 - sale.date.dayOfWeek());
        else if (groupBy == QStringLiteral("Month"))
            key = QDate(sale.date.year(), sale.date.month(), 1);
        groupedSales[key] += sale.total;
    }

    std::sort(report.allSales.begin(), report.allSales.end(),
              [](const SaleRecord &left, const SaleRecord &right) {
                  if (left.date != right.date)
                      return left.date > right.date;
                  return left.time > right.time;
              });
    report.recentSales = report.allSales;
    if (report.recentSales.size() > 12)
        report.recentSales.resize(12);

    report.averageBasket = report.orderCount > 0
        ? report.totalSales / report.orderCount
        : 0.0;

    for (auto it = groupedSales.cbegin(); it != groupedSales.cend(); ++it) {
        QString label;
        if (groupBy == QStringLiteral("Week"))
            label = QStringLiteral("Week of %1").arg(it.key().toString(QStringLiteral("dd MMM")));
        else if (groupBy == QStringLiteral("Month"))
            label = it.key().toString(QStringLiteral("MMM yyyy"));
        else
            label = it.key().toString(QStringLiteral("dd MMM"));
        report.trend.append({label, it.value()});
    }

    return report;
}

BestSellerReport ReportsLogic::bestSellers(const QDate &from, const QDate &to,
                                           bool rankByRevenue) const
{
    BestSellerReport report;
    if (!from.isValid() || !to.isValid() || from > to)
        return report;

    QMap<QString, RankedProduct> totalsByProduct;
    QMap<QString, double> totalsByCategory;
    for (const ProductSaleRecord &entry : productEntries_) {
        if (entry.date < from || entry.date > to)
            continue;

        RankedProduct &product = totalsByProduct[entry.name];
        product.name = entry.name;
        product.category = entry.category;
        product.unitsSold += entry.units;
        product.revenue += entry.revenue;
        totalsByCategory[entry.category] += entry.revenue;
        report.totalUnitsSold += entry.units;
    }

    report.distinctProducts = totalsByProduct.size();
    report.products.reserve(totalsByProduct.size());
    for (auto it = totalsByProduct.cbegin(); it != totalsByProduct.cend(); ++it)
        report.products.append(it.value());

    std::sort(report.products.begin(), report.products.end(),
              [rankByRevenue](const RankedProduct &left, const RankedProduct &right) {
                  const double leftValue = rankByRevenue ? left.revenue : left.unitsSold;
                  const double rightValue = rankByRevenue ? right.revenue : right.unitsSold;
                  if (!qFuzzyCompare(leftValue + 1.0, rightValue + 1.0))
                      return leftValue > rightValue;
                  return left.name < right.name;
              });

    if (!report.products.isEmpty())
        report.topProduct = report.products.first().name;

    for (auto it = totalsByCategory.cbegin(); it != totalsByCategory.cend(); ++it) {
        if (it.value() > report.topCategoryRevenue) {
            report.topCategory = it.key();
            report.topCategoryRevenue = it.value();
        }
    }

    return report;
}

LaneSimulationResult ReportsLogic::simulateQueues(int laneCount, int customerCount,
                                                  int serviceMinutes) const
{
    LaneSimulationResult result;
    laneCount = std::clamp(laneCount, 1, 12);
    customerCount = std::clamp(customerCount, 1, 200);
    serviceMinutes = std::clamp(serviceMinutes, 1, 20);
    result.totalCustomers = customerCount;

    QVector<double> laneAvailableSeconds(laneCount, 0.0);
    QVector<double> laneWaitTotals(laneCount, 0.0);
    QVector<int> laneCustomers(laneCount, 0);
    const double serviceSeconds = serviceMinutes * 60.0;
    const double arrivalIntervalSeconds = std::max(1.0, serviceSeconds / 3.0);
    double totalWaitSeconds = 0.0;
    double finalCompletionSeconds = 0.0;

    for (int customer = 0; customer < customerCount; ++customer) {
        const double arrivalSeconds = customer * arrivalIntervalSeconds;
        int selectedLane = 0;
        for (int lane = 1; lane < laneCount; ++lane) {
            if (laneAvailableSeconds.at(lane) < laneAvailableSeconds.at(selectedLane))
                selectedLane = lane;
        }

        const double startSeconds = std::max(arrivalSeconds, laneAvailableSeconds.at(selectedLane));
        const double waitSeconds = startSeconds - arrivalSeconds;
        laneWaitTotals[selectedLane] += waitSeconds;
        totalWaitSeconds += waitSeconds;
        laneAvailableSeconds[selectedLane] = startSeconds + serviceSeconds;
        finalCompletionSeconds = std::max(finalCompletionSeconds, laneAvailableSeconds.at(selectedLane));
        ++laneCustomers[selectedLane];
    }

    result.averageWaitMinutes = customerCount > 0
        ? totalWaitSeconds / customerCount / 60.0
        : 0.0;
    const double simulationHorizon = std::max(1.0, finalCompletionSeconds);
    for (int lane = 0; lane < laneCount; ++lane) {
        LaneStatus status;
        status.laneNumber = lane + 1;
        status.customers = laneCustomers.at(lane);
        status.averageWaitMinutes = status.customers > 0
            ? laneWaitTotals.at(lane) / status.customers / 60.0
            : 0.0;
        status.loadPercent = static_cast<int>(std::round(
            laneAvailableSeconds.at(lane) / simulationHorizon * 100.0));
        result.lanes.append(status);
    }

    return result;
}

} // namespace Reports
