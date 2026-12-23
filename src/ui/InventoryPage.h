#ifndef INVENTORYPAGE_H
#define INVENTORYPAGE_H

#include "db/Database.h"
#include <QStringList>
#include <QWidget>

class QLabel;
class QLineEdit;
class QTableWidget;

class InventoryPage : public QWidget
{
    Q_OBJECT
public:
    explicit InventoryPage(Database &db, QWidget *parent = nullptr);

public slots:
    void refresh();

signals:
    void productsChanged();             // emitted after add / edit / delete / restock

private slots:
    void onAdd();
    void onEdit();
    void onDelete();
    void onRestock();

private:
    int selectedProductId() const;
    QStringList knownCategories() const;

    Database &m_db;
    QLineEdit *m_search;
    QTableWidget *m_table;
    QLabel *m_summary;
};

#endif // INVENTORYPAGE_H
