#include "ui/ReportsPage.h"
#include "ui_ReportsPage.h"

#include "models/Money.h"
#include "ui/ReceiptDialog.h"

#include <QDateEdit>
#include <QFile>
#include <QFileDialog>
#include <QFrame>
#include <QGridLayout>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QLayoutItem>
#include <QLocale>
#include <QMessageBox>
#include <QPainter>
#include <QPainterPath>
#include <QProgressBar>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QTextStream>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>
#include <functional>

namespace {

const QString kGreen = QStringLiteral("#176f4b");
const QString kGreenBright = QStringLiteral("#24945d");
const QString kText = QStringLiteral("#263b32");
const QString kMuted = QStringLiteral("#6c8176");

QString money(double amount)
{
    const QLocale locale(QLocale::English, QLocale::Egypt);
    return QStringLiteral("EGP %1").arg(locale.toString(amount, 'f', 2));
}

QString csvField(QString value)
{
    value.replace('"', QStringLiteral("\"\""));
    if (value.contains(',') || value.contains('"') || value.contains('\n'))
        value = QStringLiteral("\"%1\"").arg(value);
    return value;
}

QLabel *makeLabel(const QString &text, int size = 10, bool bold = false,
                  const QString &color = kText, QWidget *parent = nullptr)
{
    auto *label = new QLabel(text, parent);
    label->setStyleSheet(QStringLiteral("QLabel { color: %1; font-size: %2px; %3 }")
                             .arg(color)
                             .arg(size)
                             .arg(bold ? QStringLiteral("font-weight: 600;") : QString()));
    return label;
}

QFrame *makePanel(QWidget *parent = nullptr)
{
    auto *frame = new QFrame(parent);
    frame->setObjectName(QStringLiteral("panel"));
    frame->setFrameShape(QFrame::StyledPanel);
    return frame;
}

void styleTable(QTableWidget *table)
{
    table->setAlternatingRowColors(true);
    table->setShowGrid(false);
    table->setWordWrap(false);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->verticalHeader()->hide();
    table->verticalHeader()->setDefaultSectionSize(36);
    table->horizontalHeader()->setMinimumHeight(36);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setStyleSheet(QStringLiteral(
        "QTableWidget { background: white; alternate-background-color: #f6faf7; border: 1px solid #e3ece6; border-radius: 3px; color: %1; selection-background-color: #dceee3; selection-color: %1; }"
        "QHeaderView::section { background: %2; color: white; border: none; border-right: 1px solid #32805f; padding: 8px; font-weight: 600; }"
        "QTableWidget::item { padding-left: 8px; border-bottom: 1px solid #edf2ee; }").arg(kText, kGreen));
}

void writeCsvFile(QWidget *parent, const QString &suggestedName,
                  const QStringList &headers, const QVector<QStringList> &rows)
{
    const QString path = QFileDialog::getSaveFileName(
        parent, QStringLiteral("Export report"), suggestedName,
        QStringLiteral("CSV files (*.csv)"));
    if (path.isEmpty())
        return;

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(parent, QStringLiteral("Export failed"),
                             QStringLiteral("The file could not be opened for writing."));
        return;
    }

    file.write("\xEF\xBB\xBF");
    QTextStream stream(&file);
    auto writeRow = [&stream](const QStringList &fields) {
        QStringList escaped;
        escaped.reserve(fields.size());
        for (const QString &field : fields)
            escaped.append(csvField(field));
        stream << escaped.join(QLatin1Char(',')) << QLatin1Char('\n');
    };
    writeRow(headers);
    for (const QStringList &row : rows)
        writeRow(row);
    file.close();
    QMessageBox::information(parent, QStringLiteral("Export complete"),
                             QStringLiteral("The report was saved as a CSV file."));
}

QString laneWaitText(double minutes)
{
    const int totalSeconds = std::max(0, static_cast<int>(std::round(minutes * 60.0)));
    return QStringLiteral("%1:%2 min")
        .arg(totalSeconds / 60, 2, 10, QLatin1Char('0'))
        .arg(totalSeconds % 60, 2, 10, QLatin1Char('0'));
}

} // namespace

SalesTrendChart::SalesTrendChart(QWidget *parent) : QWidget(parent)
{
    setMinimumHeight(220);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

void SalesTrendChart::setPoints(const QVector<Reports::SalesPoint> &newPoints)
{
    points = newPoints;
    update();
}

void SalesTrendChart::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    const QRectF plot = QRectF(rect()).adjusted(42, 12, -12, -34);
    painter.setFont(QFont(QStringLiteral("Segoe UI"), 8));

    for (int i = 0; i < 4; ++i) {
        const qreal y = plot.top() + plot.height() * i / 3.0;
        painter.setPen(QPen(QColor("#e7eee9"), 1, Qt::DashLine));
        painter.drawLine(QPointF(plot.left(), y), QPointF(plot.right(), y));
    }

    if (points.isEmpty()) {
        painter.setPen(QColor(kMuted));
        painter.drawText(rect(), Qt::AlignCenter, QStringLiteral("No sales for this period"));
        return;
    }

    double maximum = 0.0;
    for (const auto &point : points)
        maximum = std::max(maximum, point.amount);
    maximum = std::max(1.0, maximum);
    const qreal slot = plot.width() / points.size();
    const int labelStep = std::max(1, static_cast<int>(std::ceil(points.size() / 10.0)));
    QPainterPath line;

    for (int i = 0; i < points.size(); ++i) {
        const qreal x = plot.left() + slot * (i + 0.5);
        const qreal y = plot.bottom() - plot.height() * points.at(i).amount / maximum;
        const QRectF bar(x - slot * 0.20, y, std::max<qreal>(2.0, slot * 0.40), plot.bottom() - y);
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor("#dcefe3"));
        painter.drawRoundedRect(bar, 3, 3);
        if (i == 0)
            line.moveTo(x, y);
        else
            line.lineTo(x, y);

        if (i % labelStep == 0 || i == points.size() - 1) {
            painter.setPen(QColor(kMuted));
            painter.drawText(QRectF(x - slot * labelStep / 2, plot.bottom() + 8,
                                    slot * labelStep, 18), Qt::AlignHCenter, points.at(i).label);
        }
    }

    painter.setPen(QPen(QColor(kGreenBright), 2.5));
    painter.setBrush(Qt::NoBrush);
    painter.drawPath(line);
    for (int i = 0; i < points.size(); ++i) {
        const qreal x = plot.left() + slot * (i + 0.5);
        const qreal y = plot.bottom() - plot.height() * points.at(i).amount / maximum;
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(kGreenBright));
        painter.drawEllipse(QPointF(x, y), 3.5, 3.5);
    }
}

ReportsPage::ReportsPage(Database &db, QWidget *parent)
    : QWidget(parent)
    , m_db(db)
    , ui(new Ui::ReportsPage)
    , reportsLogic(std::make_unique<Reports::ReportsLogic>())
{
    ui->setupUi(this);
    ui->headerWidget->setAttribute(Qt::WA_StyledBackground, true);
    ui->headerWidget->setStyleSheet(QStringLiteral("background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #176f4b, stop:1 #24945d);"));
    ui->navigationWidget->setStyleSheet(QStringLiteral("background: #e8f3ec; border-bottom: 1px solid #d4e3da;"));
    ui->pageStack->setAttribute(Qt::WA_StyledBackground, true);
    ui->salesPage->setAttribute(Qt::WA_StyledBackground, true);
    ui->bestPage->setAttribute(Qt::WA_StyledBackground, true);
    ui->lanePage->setAttribute(Qt::WA_StyledBackground, true);
    auto *chartLayout = new QVBoxLayout(ui->chartContainer);
    chartLayout->setContentsMargins(0, 0, 0, 0);
    auto *salesTrendChart = new SalesTrendChart(ui->chartContainer);
    chartLayout->addWidget(salesTrendChart);

    const QDate today = QDate::currentDate();
    ui->salesFromDate->setDate(today.addDays(-12));
    ui->salesToDate->setDate(today);
    ui->bestFromDate->setDate(today.addDays(-12));
    ui->bestToDate->setDate(today);
    styleTable(ui->salesTable);
    styleTable(ui->bestTable);

    const QList<QPushButton *> navigationButtons{
        ui->salesNavButton, ui->bestNavButton, ui->laneNavButton
    };
    for (int index = 0; index < navigationButtons.size(); ++index) {
        QPushButton *button = navigationButtons.at(index);
        const bool active = index == 0;
        button->setChecked(active);
        button->setStyleSheet(active
            ? QStringLiteral("QPushButton { background: #176f4b; color: white; border: 1px solid #176f4b; border-radius: 5px; padding: 0 15px; font-weight: 600; }")
            : QStringLiteral("QPushButton { background: transparent; color: #263b32; border: 1px solid transparent; border-radius: 5px; padding: 0 15px; }") );
        connect(button, &QPushButton::clicked, this, [this, navigationButtons, index]() {
            ui->pageStack->setCurrentIndex(index);
            for (int i = 0; i < navigationButtons.size(); ++i) {
                const bool selected = i == index;
                navigationButtons.at(i)->setChecked(selected);
                navigationButtons.at(i)->setStyleSheet(selected
                    ? QStringLiteral("QPushButton { background: #176f4b; color: white; border: 1px solid #176f4b; border-radius: 5px; padding: 0 15px; font-weight: 600; }")
                    : QStringLiteral("QPushButton { background: transparent; color: #263b32; border: 1px solid transparent; border-radius: 5px; padding: 0 15px; }") );
            }
        });
    }

    auto refreshSales = [this, salesTrendChart]() {
        loadFromDatabase();
        const Reports::SalesReport report = reportsLogic->salesReport(
            ui->salesFromDate->date(), ui->salesToDate->date(),
            ui->salesGroupingCombo->currentText());
        ui->salesTotalValue->setText(money(report.totalSales));
        ui->salesOrdersValue->setText(QLocale(QLocale::English).toString(report.orderCount));
        ui->salesBasketValue->setText(money(report.averageBasket));
        ui->chartCaptionLabel->setText(QStringLiteral("Sales by %1 · EGP")
            .arg(ui->salesGroupingCombo->currentText().toLower()));
        salesTrendChart->setPoints(report.trend);

        ui->salesTable->clearContents();
        ui->salesTable->setRowCount(report.recentSales.size());
        for (int row = 0; row < report.recentSales.size(); ++row) {
            const Reports::SaleRecord &sale = report.recentSales.at(row);
            const QStringList cells{
                sale.receipt,
                QStringLiteral("%1, %2").arg(sale.date.toString(QStringLiteral("dd MMM yyyy")),
                                               sale.time.toString(QStringLiteral("HH:mm"))),
                sale.cashier, QString::number(sale.itemCount),
                QLocale(QLocale::English).toString(sale.total, 'f', 2)
            };
            for (int column = 0; column < cells.size(); ++column)
                ui->salesTable->setItem(row, column, new QTableWidgetItem(cells.at(column)));
        }
    };
    refreshSalesReport = refreshSales;

    auto refreshBestSellers = [this]() {
        loadFromDatabase();
        const bool rankByRevenue = ui->bestRankingCombo->currentText() == QStringLiteral("Revenue");
        const Reports::BestSellerReport report = reportsLogic->bestSellers(
            ui->bestFromDate->date(), ui->bestToDate->date(), rankByRevenue);
        ui->bestUnitsValue->setText(QLocale(QLocale::English).toString(report.totalUnitsSold));
        if (report.products.isEmpty()) {
            ui->bestProductValue->setText(QStringLiteral("—"));
            ui->bestProductCaption->setText(QStringLiteral("No sales in selected period"));
            ui->bestCategoryValue->setText(QStringLiteral("—"));
            ui->bestCategoryCaption->setText(QStringLiteral("No category totals"));
        } else {
            ui->bestProductValue->setText(report.topProduct);
            ui->bestProductCaption->setText(rankByRevenue
                ? QStringLiteral("Highest product revenue") : QStringLiteral("Ranked by units sold"));
            ui->bestCategoryValue->setText(report.topCategory);
            ui->bestCategoryCaption->setText(money(report.topCategoryRevenue));
        }

        ui->bestTable->clearContents();
        ui->bestTable->setRowCount(report.products.size());
        for (int row = 0; row < report.products.size(); ++row) {
            const Reports::RankedProduct &product = report.products.at(row);
            const QStringList cells{
                QString::number(row + 1), product.name, product.category,
                QLocale(QLocale::English).toString(product.unitsSold),
                QLocale(QLocale::English).toString(product.revenue, 'f', 2)
            };
            for (int column = 0; column < cells.size(); ++column)
                ui->bestTable->setItem(row, column, new QTableWidgetItem(cells.at(column)));
        }
    };
    refreshBestSellersReport = refreshBestSellers;

    auto connectDateRange = [this](QDateEdit *from, QDateEdit *to,
                                   const std::function<void()> &refresh) {
        connect(from, &QDateEdit::dateChanged, this, [from, to, refresh](const QDate &date) {
            if (date > to->date())
                to->setDate(date);
            refresh();
        });
        connect(to, &QDateEdit::dateChanged, this, [from, to, refresh](const QDate &date) {
            if (date < from->date())
                from->setDate(date);
            refresh();
        });
    };

    connectDateRange(ui->salesFromDate, ui->salesToDate, refreshSales);
    connect(ui->salesGroupingCombo, &QComboBox::currentTextChanged, this,
            [refreshSales](const QString &) { refreshSales(); });
    connect(ui->salesRefreshButton, &QPushButton::clicked, this, refreshSales);
    connect(ui->salesExportButton, &QPushButton::clicked, this, [this]() {
        const Reports::SalesReport report = reportsLogic->salesReport(
            ui->salesFromDate->date(), ui->salesToDate->date(), ui->salesGroupingCombo->currentText());
        QVector<QStringList> rows;
        rows.reserve(report.allSales.size() + 4);
        rows.append({QStringLiteral("Period sales"), money(report.totalSales)});
        rows.append({QStringLiteral("Completed orders"), QString::number(report.orderCount)});
        rows.append({QStringLiteral("Average basket"), money(report.averageBasket)});
        rows.append(QStringList{});
        for (const Reports::SaleRecord &sale : report.allSales)
            rows.append({sale.receipt, sale.date.toString(QStringLiteral("yyyy-MM-dd")),
                         sale.time.toString(QStringLiteral("HH:mm")), sale.cashier,
                         QString::number(sale.itemCount),
                         QLocale(QLocale::English).toString(sale.total, 'f', 2)});
        writeCsvFile(this, QStringLiteral("sales-report.csv"),
                     {QStringLiteral("Receipt"), QStringLiteral("Date"), QStringLiteral("Time"),
                      QStringLiteral("Cashier"), QStringLiteral("Items"), QStringLiteral("Total EGP")}, rows);
    });

    connectDateRange(ui->bestFromDate, ui->bestToDate, refreshBestSellers);
    connect(ui->bestRankingCombo, &QComboBox::currentTextChanged, this,
            [refreshBestSellers](const QString &) { refreshBestSellers(); });
    connect(ui->bestRefreshButton, &QPushButton::clicked, this, refreshBestSellers);
    connect(ui->bestExportButton, &QPushButton::clicked, this, [this]() {
        const bool rankByRevenue = ui->bestRankingCombo->currentText() == QStringLiteral("Revenue");
        const Reports::BestSellerReport report = reportsLogic->bestSellers(
            ui->bestFromDate->date(), ui->bestToDate->date(), rankByRevenue);
        QVector<QStringList> rows;
        rows.reserve(report.products.size());
        for (int index = 0; index < report.products.size(); ++index) {
            const Reports::RankedProduct &product = report.products.at(index);
            rows.append({QString::number(index + 1), product.name, product.category,
                         QString::number(product.unitsSold),
                         QLocale(QLocale::English).toString(product.revenue, 'f', 2)});
        }
        writeCsvFile(this, QStringLiteral("best-sellers.csv"),
                     {QStringLiteral("Rank"), QStringLiteral("Product"), QStringLiteral("Category"),
                      QStringLiteral("Units sold"), QStringLiteral("Revenue EGP")}, rows);
    });

    auto renderLanes = [this](const Reports::LaneSimulationResult *result) {
        while (QLayoutItem *item = ui->laneGrid->takeAt(0)) {
            if (QWidget *widget = item->widget())
                widget->deleteLater();
            delete item;
        }

        const int laneCount = ui->laneCountInput->value();
        ui->openLanesValue->setText(QString::number(laneCount));
        if (result) {
            ui->queueCustomersValue->setText(QLocale(QLocale::English).toString(result->totalCustomers));
            ui->queueCustomersCaption->setText(QStringLiteral("Customers assigned across all lanes"));
            ui->waitValue->setText(laneWaitText(result->averageWaitMinutes));
            ui->simulationNoteLabel->setText(QStringLiteral("Simulation complete · estimated from the values above."));
        } else {
            ui->queueCustomersValue->setText(QStringLiteral("0"));
            ui->queueCustomersCaption->setText(QStringLiteral("Enter values and run the simulation"));
            ui->waitValue->setText(QStringLiteral("—"));
            ui->simulationNoteLabel->setText(QStringLiteral("Local simulation preview · no live checkout data connected."));
        }

        for (int index = 0; index < laneCount; ++index) {
            Reports::LaneStatus status;
            status.laneNumber = index + 1;
            if (result && index < result->lanes.size())
                status = result->lanes.at(index);

            auto *laneCard = makePanel();
            auto *cardLayout = new QVBoxLayout(laneCard);
            cardLayout->setContentsMargins(14, 12, 14, 13);
            cardLayout->setSpacing(8);
            auto *top = new QHBoxLayout;
            top->addWidget(makeLabel(QStringLiteral("Lane %1").arg(status.laneNumber, 2, 10, QLatin1Char('0')), 12, true));
            top->addStretch();
            top->addWidget(makeLabel(result ? QStringLiteral("●  Open") : QStringLiteral("●  Ready"),
                                     9, true, kGreenBright));
            cardLayout->addLayout(top);
            cardLayout->addWidget(makeLabel(QStringLiteral("Queue load"), 10, false, kMuted));

            auto *progress = new QProgressBar;
            progress->setRange(0, 100);
            progress->setValue(result ? status.loadPercent : 0);
            progress->setTextVisible(false);
            progress->setFixedHeight(8);
            progress->setStyleSheet(QStringLiteral("QProgressBar { background: #e8f0eb; border: none; border-radius: 4px; } QProgressBar::chunk { background: #24945d; border-radius: 4px; }"));
            cardLayout->addWidget(progress);

            auto *metrics = new QHBoxLayout;
            metrics->addWidget(makeLabel(QStringLiteral("%1 customers").arg(status.customers), 10, true, kText));
            metrics->addStretch();
            metrics->addWidget(makeLabel(result
                ? QStringLiteral("Wait %1").arg(laneWaitText(status.averageWaitMinutes))
                : QStringLiteral("Waiting —"), 10, false, kMuted));
            cardLayout->addLayout(metrics);
            ui->laneGrid->addWidget(laneCard, index / 2, index % 2);
        }
    };

    connect(ui->startSimulationButton, &QPushButton::clicked, this,
            [this, renderLanes]() {
        const Reports::LaneSimulationResult result = reportsLogic->simulateQueues(
            ui->laneCountInput->value(), ui->customerCountInput->value(), ui->serviceTimeInput->value());
        renderLanes(&result);
    });
    connect(ui->resetSimulationButton, &QPushButton::clicked, this,
            [this, renderLanes]() {
        ui->laneCountInput->setValue(4);
        ui->customerCountInput->setValue(24);
        ui->serviceTimeInput->setValue(3);
        renderLanes(nullptr);
    });
    auto invalidateSimulation = [renderLanes]() { renderLanes(nullptr); };
    connect(ui->laneCountInput, qOverload<int>(&QSpinBox::valueChanged), this,
            [this, invalidateSimulation](int value) {
        ui->openLanesValue->setText(QString::number(value));
        invalidateSimulation();
    });
    connect(ui->customerCountInput, qOverload<int>(&QSpinBox::valueChanged), this,
            [invalidateSimulation](int) { invalidateSimulation(); });
    connect(ui->serviceTimeInput, qOverload<int>(&QSpinBox::valueChanged), this,
            [invalidateSimulation](int) { invalidateSimulation(); });

    ui->salesTable->setToolTip(QStringLiteral("Double-click a sale to see its receipt"));
    connect(ui->salesTable, &QTableWidget::cellDoubleClicked, this, [this](int row, int) {
        if (QTableWidgetItem *item = ui->salesTable->item(row, 0)) {
            const SaleDetail sale = m_db.saleDetail(item->text().toInt());
            if (sale.id > 0)
                ReceiptDialog(sale, this).exec();
        }
    });

    renderLanes(nullptr);
    refreshSales();
    refreshBestSellers();
}

ReportsPage::~ReportsPage()
{
    delete ui;
}

void ReportsPage::refresh()
{
    if (refreshSalesReport)
        refreshSalesReport();
    if (refreshBestSellersReport)
        refreshBestSellersReport();
}

// Loads every sale in the widest date range either report is currently showing.
// ReportsLogic then filters by each report's own dates. Cents become EGP doubles here.
void ReportsPage::loadFromDatabase()
{
    const QDate from = qMin(ui->salesFromDate->date(), ui->bestFromDate->date());
    const QDate to = qMax(ui->salesToDate->date(), ui->bestToDate->date());

    QVector<Reports::SaleRecord> sales;
    for (const SaleReportRow &row : m_db.saleReportRows(from, to)) {
        Reports::SaleRecord record;
        record.receipt = QString::number(row.id);
        record.date = row.createdAt.date();
        record.time = row.createdAt.time();
        record.cashier = row.cashier;
        record.itemCount = row.itemCount;
        record.total = Money::toDouble(row.totalCents);
        sales.append(record);
    }

    QVector<Reports::ProductSaleRecord> productSales;
    for (const ProductSalesRow &row : m_db.productSalesRows(from, to))
        productSales.append({row.name, row.category, row.date, row.units, Money::toDouble(row.revenueCents)});

    reportsLogic->setSalesData(sales);
    reportsLogic->setProductSalesData(productSales);
}
