#include "db/Database.h"
#include "ui/LoginDialog.h"
#include "ui/MainWindow.h"

#include <QApplication>
#include <QIcon>
#include <QIcon>
#include <QDir>
#include <QMessageBox>
#include <QStandardPaths>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setOrganizationName("MiniPOS");
    QApplication::setApplicationName("MiniPOS");       // keeps the data folder name stable
    QApplication::setApplicationDisplayName("K Market Yalla");
    app.setWindowIcon(QIcon(":/icon.png"));
    app.setWindowIcon(QIcon(":/icon.png"));

    // The database file lives in the per-user data folder, e.g.
    // %APPDATA%/MiniPOS/MiniPOS on Windows or ~/.local/share/MiniPOS on Linux.
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dir);

    Database db;
    QString error;
    if (!db.open(dir + "/minipos.db", &error)) {
        QMessageBox::critical(nullptr, QObject::tr("Database error"),
                              QObject::tr("Could not open the database:\n%1").arg(error));
        return 1;
    }

    // Log in -> work -> (optionally) log out -> log in again ...
    while (true) {
        LoginDialog login(db);
        if (login.exec() != QDialog::Accepted)
            return 0;

        MainWindow window(db, login.user());
        window.show();
        app.exec();
        if (!window.loggedOut())
            return 0;
    }
}
