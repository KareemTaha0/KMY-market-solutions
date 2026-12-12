#include <QApplication>
#include "CheckoutTab.h"

// ملف تجربة بس: بيفتح تاب الشيك اوت في نافذة لوحدها
// عشان تتأكد إنه شغال قبل ما تدمجه مع تابات زمايلك.
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    CheckoutTab checkoutTab;
    checkoutTab.setWindowTitle("Checkout Tab - Test Run");
    checkoutTab.resize(1100, 700);
    checkoutTab.show();

    return app.exec();
}
