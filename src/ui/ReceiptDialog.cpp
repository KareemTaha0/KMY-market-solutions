#include "ui/ReceiptDialog.h"
#include "models/Receipt.h"

#include <QDialogButtonBox>
#include <QFile>
#include <QFileDialog>
#include <QFontDatabase>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QTextStream>
#include <QVBoxLayout>

ReceiptDialog::ReceiptDialog(const SaleDetail &sale, QWidget *parent)
    : QDialog(parent), m_sale(sale), m_text(Receipt::format(sale))
{
    setWindowTitle(tr("Receipt #%1").arg(sale.id));

    auto *view = new QPlainTextEdit(m_text);
    view->setReadOnly(true);
    view->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    view->setLineWrapMode(QPlainTextEdit::NoWrap);

    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Close);
    auto *save = buttons->addButton(tr("Save as text..."), QDialogButtonBox::ActionRole);
    connect(save, &QPushButton::clicked, this, &ReceiptDialog::saveToFile);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::accept);

    auto *layout = new QVBoxLayout(this);
    layout->addWidget(view);
    layout->addWidget(buttons);
    resize(460, 520);
}

void ReceiptDialog::saveToFile()
{
    const QString path = QFileDialog::getSaveFileName(
        this, tr("Save receipt"), QStringLiteral("receipt_%1.txt").arg(m_sale.id), tr("Text files (*.txt)"));
    if (path.isEmpty())
        return;
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, tr("Save receipt"), tr("Could not write the file."));
        return;
    }
    QTextStream(&f) << m_text;
}
