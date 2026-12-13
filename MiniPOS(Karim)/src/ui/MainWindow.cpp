#include "ui/MainWindow.h"
#include "ui/CheckoutPage.h"
#include "ui/InventoryPage.h"
#include "ui/ReportsPage.h"

#include <QAction>
#include <QLabel>
#include <QMenuBar>
#include <QStatusBar>
#include <QTabWidget>

MainWindow::MainWindow(Database &db, const Database::User &user, QWidget *parent)
    : QMainWindow(parent), m_db(db), m_user(user)
{
    setWindowTitle(tr("K Market Yalla"));
    resize(1100, 700);

    m_tabs = new QTabWidget(this);
    m_checkout = new CheckoutPage(m_db, m_user);
    m_tabs->addTab(m_checkout, tr("Checkout"));

    // Role-based access: cashiers only see the Checkout tab.
    if (m_user.isManager()) {
        m_inventory = new InventoryPage(m_db);
        m_reports = new ReportsPage(m_db);
        m_tabs->addTab(m_inventory, tr("Inventory"));
        m_tabs->addTab(m_reports, tr("Reports"));

        // Keep the other tabs up to date: after a sale, and whenever a tab is opened.
        connect(m_inventory, &InventoryPage::productsChanged, m_checkout, &CheckoutPage::refreshProducts);
        connect(m_checkout, &CheckoutPage::saleCompleted, m_inventory, &InventoryPage::refresh);
        connect(m_checkout, &CheckoutPage::saleCompleted, m_reports, &ReportsPage::refresh);
        connect(m_tabs, &QTabWidget::currentChanged, this, [this](int index) {
            QWidget *w = m_tabs->widget(index);
            if (w == m_inventory)
                m_inventory->refresh();
            else if (w == m_reports)
                m_reports->refresh();
            else {
                m_checkout->refreshProducts();
                m_checkout->focusScanField();
            }
        });
    }
    setCentralWidget(m_tabs);

    auto *fileMenu = menuBar()->addMenu(tr("&File"));
    auto *logout = fileMenu->addAction(tr("&Log out"));
    logout->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_L));
    connect(logout, &QAction::triggered, this, [this] {
        m_loggedOut = true;
        close();
    });
    auto *quit = fileMenu->addAction(tr("&Exit"));
    quit->setShortcut(QKeySequence::Quit);
    connect(quit, &QAction::triggered, this, &QWidget::close);

    statusBar()->addPermanentWidget(new QLabel(
        tr("Logged in as %1 (%2)").arg(m_user.username, m_user.isManager() ? tr("manager") : tr("cashier"))));

    m_checkout->focusScanField();
}
