#include "ui/ReportsPage.h"
#include "models/Money.h"
#include "ui/ReceiptDialog.h"

#include <QDateEdit>
#include <QFile>
#include <QFileDialog>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QTextStream>
#include <QVBoxLayout>

namespace {
QLabel *bigNumber()
{
    auto *l = new QLabel(QStringLiteral("-"));
    l->setStyleSheet("font-size: 20px; font-weight: bold;");
    return l;
}

QTableWidget *makeTable(const QStringList &headers)
{
    auto *t = new QTableWidget(0, headers.size());
    t->setHorizontalHeaderLabels(headers);
    t->setEditTriggers(QAbstractItemView::NoEditTriggers);
    t->setSelectionBehavior(QAbstractItemView::SelectRows);
    t->verticalHeader()->hide();
    t->horizontalHeader()->setStretchLastSection(true);
    return t;
}

QTableWidgetItem *cell(const QString &text, bool right = false)
{
    auto *i = new QTableWidgetItem(text);
    if (right)
        i->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
    return i;
}
} // namespace

ReportsPage::ReportsPage(Database &db, QWidget *parent) : QWidget(parent), m_db(db)
{
    m_from = new QDateEdit(QDate::currentDate());
    m_to = new QDateEdit(QDate::currentDate());
    for (QDateEdit *d : {m_from, m_to}) {
        d->setCalendarPopup(true);
        d->setDisplayFormat("yyyy-MM-dd");
    }
    auto *today = new QPushButton(tr("Today"));
    auto *month = new QPushButton(tr("This month"));
    auto *refreshBtn = new QPushButton(tr("Refresh"));
    auto *exportBtn = new QPushButton(tr("Export CSV..."));

    auto *filter = new QHBoxLayout;
    filter->addWidget(new QLabel(tr("From")));
    filter->addWidget(m_from);
    filter->addWidget(new QLabel(tr("To")));
    filter->addWidget(m_to);
    filter->addWidget(today);
    filter->addWidget(month);
    filter->addWidget(refreshBtn);
    filter->addStretch();
    filter->addWidget(exportBtn);

    m_sales = bigNumber();
    m_items = bigNumber();
    m_revenue = bigNumber();
    m_tax = bigNumber();
    m_average = bigNumber();
    auto *cards = new QGridLayout;
    const QPair<QString, QLabel *> info[] = {
        {tr("Sales"), m_sales}, {tr("Items sold"), m_items}, {tr("Revenue"), m_revenue},
        {tr("VAT collected"), m_tax}, {tr("Average sale"), m_average}};
    int col = 0;
    for (const auto &p : info) {
        cards->addWidget(new QLabel(p.first), 0, col);
        cards->addWidget(p.second, 1, col);
        ++col;
    }
    auto *summaryBox = new QGroupBox(tr("Summary"));
    summaryBox->setLayout(cards);

    m_top = makeTable({tr("Product"), tr("Units sold"), tr("Revenue")});
    m_top->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_history = makeTable({tr("Receipt #"), tr("Date / time"), tr("Cashier"), tr("Total")});
    m_history->setToolTip(tr("Double-click a sale to see its receipt"));
    m_history->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    m_history->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);

    auto *topBox = new QGroupBox(tr("Top sellers"));
    auto *topLayout = new QVBoxLayout(topBox);
    topLayout->addWidget(m_top);
    auto *histBox = new QGroupBox(tr("Sales history"));
    auto *histLayout = new QVBoxLayout(histBox);
    histLayout->addWidget(m_history);

    auto *tables = new QHBoxLayout;
    tables->addWidget(topBox, 2);
    tables->addWidget(histBox, 3);

    auto *layout = new QVBoxLayout(this);
    layout->addLayout(filter);
    layout->addWidget(summaryBox);
    layout->addLayout(tables, 1);

    connect(refreshBtn, &QPushButton::clicked, this, &ReportsPage::refresh);
    connect(m_from, &QDateEdit::dateChanged, this, &ReportsPage::refresh);
    connect(m_to, &QDateEdit::dateChanged, this, &ReportsPage::refresh);
    connect(today, &QPushButton::clicked, this, [this] {
        m_from->setDate(QDate::currentDate());
        m_to->setDate(QDate::currentDate());
    });
    connect(month, &QPushButton::clicked, this, [this] {
        const QDate d = QDate::currentDate();
        m_from->setDate(QDate(d.year(), d.month(), 1));
        m_to->setDate(d);
    });
    connect(exportBtn, &QPushButton::clicked, this, &ReportsPage::onExportCsv);
    connect(m_history, &QTableWidget::cellDoubleClicked, this, &ReportsPage::onOpenReceipt);

    refresh();
}

void ReportsPage::refresh()
{
    const QDate from = m_from->date();
    const QDate to = m_to->date();

    const DailySummary s = m_db.summary(from, to);
    m_sales->setText(QString::number(s.salesCount));
    m_items->setText(QString::number(s.itemsSold));
    m_revenue->setText(Money::format(s.revenueCents));
    m_tax->setText(Money::format(s.taxCents));
    m_average->setText(Money::format(s.averageCents()));

    const QVector<TopSeller> top = m_db.topSellers(from, to);
    m_top->setRowCount(top.size());
    for (int r = 0; r < top.size(); ++r) {
        m_top->setItem(r, 0, cell(top[r].name));
        m_top->setItem(r, 1, cell(QString::number(top[r].quantity), true));
        m_top->setItem(r, 2, cell(Money::format(top[r].revenueCents), true));
    }

    const QVector<SaleRow> rows = m_db.sales(from, to);
    m_history->setRowCount(rows.size());
    for (int r = 0; r < rows.size(); ++r) {
        m_history->setItem(r, 0, cell(QString::number(rows[r].id)));
        m_history->setItem(r, 1, cell(rows[r].createdAt.toString("yyyy-MM-dd HH:mm")));
        m_history->setItem(r, 2, cell(rows[r].cashier));
        m_history->setItem(r, 3, cell(Money::format(rows[r].totalCents), true));
    }
}

void ReportsPage::onOpenReceipt()
{
    const int row = m_history->currentRow();
    if (row < 0)
        return;
    const SaleDetail d = m_db.saleDetail(m_history->item(row, 0)->text().toInt());
    if (d.id > 0)
        ReceiptDialog(d, this).exec();
}

void ReportsPage::onExportCsv()
{
    const QString path = QFileDialog::getSaveFileName(
        this, tr("Export sales"), QStringLiteral("sales_%1_to_%2.csv")
                                      .arg(m_from->date().toString(Qt::ISODate), m_to->date().toString(Qt::ISODate)),
        tr("CSV files (*.csv)"));
    if (path.isEmpty())
        return;
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, tr("Export"), tr("Could not write the file."));
        return;
    }
    QTextStream out(&f);
    out << "receipt,date_time,cashier,total_egp\n";
    for (const SaleRow &r : m_db.sales(m_from->date(), m_to->date(), 100000))
        out << r.id << ',' << r.createdAt.toString("yyyy-MM-dd HH:mm") << ',' << r.cashier << ','
            << QString::number(Money::toDouble(r.totalCents), 'f', 2) << '\n';
}
