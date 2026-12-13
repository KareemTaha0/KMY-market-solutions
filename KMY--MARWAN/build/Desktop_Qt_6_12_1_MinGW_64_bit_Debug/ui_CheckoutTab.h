/********************************************************************************
** Form generated from reading UI file 'CheckoutTab.ui'
**
** Created by: Qt User Interface Compiler version 6.12.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CHECKOUTTAB_H
#define UI_CHECKOUTTAB_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CheckoutTab
{
public:
    QVBoxLayout *rootLayout;
    QWidget *brandBar;
    QHBoxLayout *brandBarLayout;
    QLabel *logoLabel;
    QVBoxLayout *brandTextLayout;
    QLabel *brandTitleLabel;
    QLabel *brandSubtitleLabel;
    QSpacerItem *brandBarSpacer;
    QStackedWidget *stackedWidget;
    QWidget *checkoutPage;
    QHBoxLayout *mainLayout;
    QVBoxLayout *leftLayout;
    QGroupBox *scanGroup;
    QHBoxLayout *scanLayout;
    QLabel *barcodeLabel;
    QLineEdit *barcodeEdit;
    QLabel *qtyLabel;
    QSpinBox *quantitySpin;
    QPushButton *addButton;
    QGroupBox *cartGroup;
    QVBoxLayout *cartLayout;
    QTableWidget *cartTable;
    QHBoxLayout *cartButtonsLayout;
    QPushButton *increaseQtyButton;
    QPushButton *decreaseQtyButton;
    QPushButton *removeItemButton;
    QSpacerItem *cartSpacer;
    QPushButton *voidButton;
    QWidget *rightPanel;
    QVBoxLayout *rightLayout;
    QGroupBox *discountGroup;
    QFormLayout *discountForm;
    QLabel *discountTypeLabel;
    QComboBox *discountTypeCombo;
    QLabel *discountValueLabel;
    QDoubleSpinBox *discountValueSpin;
    QPushButton *applyDiscountButton;
    QGroupBox *summaryGroup;
    QVBoxLayout *summaryLayout;
    QFormLayout *summaryForm;
    QLabel *itemsTitleLabel;
    QLabel *itemsCountLabel;
    QLabel *subtotalTitleLabel;
    QLabel *subtotalLabel;
    QLabel *discountTitleLabel;
    QLabel *discountLabel;
    QLabel *taxTitleLabel;
    QLabel *taxLabel;
    QFrame *totalFrame;
    QVBoxLayout *totalLayout;
    QLabel *totalTitleLabel;
    QLabel *totalValueLabel;
    QPushButton *payButton;
    QPushButton *cancelSaleButton;
    QPushButton *receiptButton;
    QSpacerItem *rightSpacer;
    QLabel *statusLabel;
    QWidget *paymentPage;
    QHBoxLayout *paymentPageLayout;
    QSpacerItem *payLeftSpacer;
    QWidget *paymentContainer;
    QVBoxLayout *paymentLayout;
    QLabel *paymentTitleLabel;
    QGroupBox *payDueGroup;
    QVBoxLayout *payDueLayout;
    QLabel *payDueValueLabel;
    QGroupBox *methodGroup;
    QHBoxLayout *methodLayout;
    QRadioButton *cashRadio;
    QRadioButton *cardRadio;
    QGroupBox *cashGroup;
    QVBoxLayout *cashLayout;
    QFormLayout *cashForm;
    QLabel *tenderedLabel;
    QDoubleSpinBox *tenderedSpin;
    QLabel *changeLabel;
    QLabel *changeValueLabel;
    QHBoxLayout *quickCashLayout;
    QPushButton *exactButton;
    QPushButton *cash50Button;
    QPushButton *cash100Button;
    QPushButton *cash200Button;
    QGroupBox *cardGroup;
    QFormLayout *cardForm;
    QLabel *cardLabel;
    QLineEdit *cardLast4Edit;
    QLabel *paymentErrorLabel;
    QHBoxLayout *paymentButtonsLayout;
    QPushButton *backButton;
    QPushButton *confirmPaymentButton;
    QSpacerItem *payBottomSpacer;
    QSpacerItem *payRightSpacer;

    void setupUi(QWidget *CheckoutTab)
    {
        if (CheckoutTab->objectName().isEmpty())
            CheckoutTab->setObjectName("CheckoutTab");
        CheckoutTab->resize(1100, 700);
        CheckoutTab->setMinimumSize(QSize(1000, 640));
        CheckoutTab->setStyleSheet(QString::fromUtf8("\n"
"#CheckoutTab { background-color: #f3f8f5; }\n"
"QStackedWidget, QStackedWidget > QWidget { background: transparent; }\n"
"QWidget { font-family: \"Segoe UI\", Arial; font-size: 10pt; color: #16301f; }\n"
"QLabel { background: transparent; }\n"
"QWidget#brandBar { background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #146C43, stop:1 #28AA64); }\n"
"QLabel#brandTitleLabel { color: white; font-size: 16pt; font-weight: 800; background: transparent; }\n"
"QLabel#brandSubtitleLabel { color: #D9F2E3; font-size: 9pt; background: transparent; }\n"
"QGroupBox { background: white; border: 1px solid #cfe3d7; border-radius: 8px; margin-top: 16px; padding: 14px 10px 10px 10px; font-weight: 600; }\n"
"QGroupBox::title { subcontrol-origin: margin; subcontrol-position: top left; left: 12px; padding: 0 6px; color: #146C43; background: transparent; }\n"
"QLineEdit, QSpinBox, QDoubleSpinBox, QComboBox { border: 1px solid #b6cdbf; border-radius: 6px; padding: 6px 8px; background: white; min-height: 22px; }\n"
"QLineEdit:"
                        "focus, QSpinBox:focus, QDoubleSpinBox:focus, QComboBox:focus { border: 2px solid #146C43; }\n"
"QPushButton { border: 1px solid #b6cdbf; border-radius: 6px; padding: 8px 14px; background: #eef5f0; }\n"
"QPushButton:hover { background: #dfeee5; }\n"
"QPushButton:pressed { background: #cce3d4; }\n"
"QPushButton#addButton { background: #146C43; color: white; border: none; font-weight: 600; }\n"
"QPushButton#addButton:hover { background: #1C8A54; }\n"
"QPushButton#payButton, QPushButton#confirmPaymentButton { background: #27AE60; color: white; border: none; font-size: 15pt; font-weight: 700; padding: 14px; }\n"
"QPushButton#payButton:hover, QPushButton#confirmPaymentButton:hover { background: #2ECC71; }\n"
"QPushButton#payButton:disabled, QPushButton#confirmPaymentButton:disabled { background: #a9c9b4; color: #eef5f0; }\n"
"QPushButton#cancelSaleButton, QPushButton#voidButton { background: #fdecea; color: #b3261e; border: 1px solid #f0b5b0; }\n"
"QPushButton#cancelSaleButton:hover, QPushButton#voidButton:hover { b"
                        "ackground: #f9d6d2; }\n"
"QTableWidget { background: white; border: 1px solid #cfe3d7; gridline-color: #e3f0e8; alternate-background-color: #f5faf7; selection-background-color: #cdeedb; selection-color: #16301f; }\n"
"QTableWidget::item { background: transparent; }\n"
"QTableWidget::item:selected, QTableWidget::item:selected:active, QTableWidget::item:selected:!active {\n"
" background-color: #cdeedb; color: #16301f;\n"
"}\n"
"QHeaderView::section { background: #146C43; color: white; padding: 8px 6px; border: none; border-right: 1px solid #1C8A54; font-weight: 600; }\n"
"QLabel#totalValueLabel { font-size: 28pt; font-weight: 800; color: #146C43; }\n"
"QLabel#totalTitleLabel { font-size: 11pt; font-weight: 600; color: #5b7d6a; }\n"
"QLabel#statusLabel { color: #5b7d6a; font-style: italic; }\n"
"QLabel#payDueValueLabel { font-size: 28pt; font-weight: 800; color: #146C43; }\n"
"QLabel#changeValueLabel { font-size: 18pt; font-weight: 700; color: #27AE60; }\n"
"QLabel#paymentErrorLabel { color: #b3261e; }\n"
"QLabe"
                        "l#paymentTitleLabel { font-size: 16pt; font-weight: 700; color: #146C43; }\n"
"QFrame#totalFrame { background: #E8F5EC; border: 1px solid #B7E0C6; border-radius: 8px; }\n"
"QDoubleSpinBox#tenderedSpin { font-size: 14pt; }\n"
"QSpinBox::up-button, QDoubleSpinBox::up-button {\n"
" subcontrol-origin: border; subcontrol-position: top right;\n"
" width: 18px; border-left: 1px solid #b6cdbf; border-top-right-radius: 6px;\n"
" background: #eef5f0;\n"
"}\n"
"QSpinBox::down-button, QDoubleSpinBox::down-button {\n"
" subcontrol-origin: border; subcontrol-position: bottom right;\n"
" width: 18px; border-left: 1px solid #b6cdbf; border-bottom-right-radius: 6px;\n"
" background: #eef5f0;\n"
"}\n"
"QSpinBox::up-button:hover, QDoubleSpinBox::up-button:hover,\n"
"QSpinBox::down-button:hover, QDoubleSpinBox::down-button:hover { background: #dfeee5; }\n"
"QSpinBox::up-arrow, QDoubleSpinBox::up-arrow {\n"
" width: 14px; height: 14px;\n"
" image: url(:/plus.png);\n"
"}\n"
"QSpinBox::down-arrow, QDoubleSpinBox::down-arrow {\n"
" w"
                        "idth: 14px; height: 14px;\n"
" image: url(:/minus.png);\n"
"}\n"
"QSpinBox::up-arrow:disabled, QSpinBox::up-arrow:off, QDoubleSpinBox::up-arrow:disabled, QDoubleSpinBox::up-arrow:off,\n"
"QSpinBox::down-arrow:disabled, QSpinBox::down-arrow:off, QDoubleSpinBox::down-arrow:disabled, QDoubleSpinBox::down-arrow:off {\n"
" opacity: 0.4;\n"
"}\n"
"   "));
        rootLayout = new QVBoxLayout(CheckoutTab);
        rootLayout->setSpacing(0);
        rootLayout->setObjectName("rootLayout");
        rootLayout->setContentsMargins(0, 0, 0, 0);
        brandBar = new QWidget(CheckoutTab);
        brandBar->setObjectName("brandBar");
        brandBar->setMinimumSize(QSize(0, 56));
        brandBar->setMaximumSize(QSize(16777215, 56));
        brandBarLayout = new QHBoxLayout(brandBar);
        brandBarLayout->setSpacing(10);
        brandBarLayout->setObjectName("brandBarLayout");
        brandBarLayout->setContentsMargins(16, 6, 16, 6);
        logoLabel = new QLabel(brandBar);
        logoLabel->setObjectName("logoLabel");
        logoLabel->setMinimumSize(QSize(40, 40));
        logoLabel->setMaximumSize(QSize(40, 40));
        logoLabel->setPixmap(QPixmap(QString::fromUtf8(":/logo.png")));
        logoLabel->setScaledContents(true);

        brandBarLayout->addWidget(logoLabel);

        brandTextLayout = new QVBoxLayout();
        brandTextLayout->setSpacing(0);
        brandTextLayout->setObjectName("brandTextLayout");
        brandTitleLabel = new QLabel(brandBar);
        brandTitleLabel->setObjectName("brandTitleLabel");

        brandTextLayout->addWidget(brandTitleLabel);

        brandSubtitleLabel = new QLabel(brandBar);
        brandSubtitleLabel->setObjectName("brandSubtitleLabel");

        brandTextLayout->addWidget(brandSubtitleLabel);


        brandBarLayout->addLayout(brandTextLayout);

        brandBarSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        brandBarLayout->addItem(brandBarSpacer);


        rootLayout->addWidget(brandBar);

        stackedWidget = new QStackedWidget(CheckoutTab);
        stackedWidget->setObjectName("stackedWidget");
        checkoutPage = new QWidget();
        checkoutPage->setObjectName("checkoutPage");
        mainLayout = new QHBoxLayout(checkoutPage);
        mainLayout->setSpacing(14);
        mainLayout->setObjectName("mainLayout");
        mainLayout->setContentsMargins(14, 10, 14, 14);
        leftLayout = new QVBoxLayout();
        leftLayout->setSpacing(6);
        leftLayout->setObjectName("leftLayout");
        scanGroup = new QGroupBox(checkoutPage);
        scanGroup->setObjectName("scanGroup");
        scanLayout = new QHBoxLayout(scanGroup);
        scanLayout->setSpacing(10);
        scanLayout->setObjectName("scanLayout");
        barcodeLabel = new QLabel(scanGroup);
        barcodeLabel->setObjectName("barcodeLabel");

        scanLayout->addWidget(barcodeLabel);

        barcodeEdit = new QLineEdit(scanGroup);
        barcodeEdit->setObjectName("barcodeEdit");
        barcodeEdit->setClearButtonEnabled(true);

        scanLayout->addWidget(barcodeEdit);

        qtyLabel = new QLabel(scanGroup);
        qtyLabel->setObjectName("qtyLabel");

        scanLayout->addWidget(qtyLabel);

        quantitySpin = new QSpinBox(scanGroup);
        quantitySpin->setObjectName("quantitySpin");
        quantitySpin->setMinimum(1);
        quantitySpin->setMaximum(999);
        quantitySpin->setValue(1);
        quantitySpin->setMinimumSize(QSize(80, 0));

        scanLayout->addWidget(quantitySpin);

        addButton = new QPushButton(scanGroup);
        addButton->setObjectName("addButton");

        scanLayout->addWidget(addButton);


        leftLayout->addWidget(scanGroup);

        cartGroup = new QGroupBox(checkoutPage);
        cartGroup->setObjectName("cartGroup");
        cartLayout = new QVBoxLayout(cartGroup);
        cartLayout->setSpacing(10);
        cartLayout->setObjectName("cartLayout");
        cartTable = new QTableWidget(cartGroup);
        if (cartTable->columnCount() < 7)
            cartTable->setColumnCount(7);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        cartTable->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        cartTable->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        cartTable->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        cartTable->setHorizontalHeaderItem(3, __qtablewidgetitem3);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        cartTable->setHorizontalHeaderItem(4, __qtablewidgetitem4);
        QTableWidgetItem *__qtablewidgetitem5 = new QTableWidgetItem();
        cartTable->setHorizontalHeaderItem(5, __qtablewidgetitem5);
        QTableWidgetItem *__qtablewidgetitem6 = new QTableWidgetItem();
        cartTable->setHorizontalHeaderItem(6, __qtablewidgetitem6);
        cartTable->setObjectName("cartTable");
        cartTable->setAlternatingRowColors(true);
        cartTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
        cartTable->setSelectionMode(QAbstractItemView::SingleSelection);
        cartTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        cartTable->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        cartTable->setShowGrid(false);
        cartTable->setWordWrap(false);
        cartTable->horizontalHeader()->setMinimumSectionSize(40);
        cartTable->horizontalHeader()->setDefaultSectionSize(92);
        cartTable->horizontalHeader()->setStretchLastSection(true);
        cartTable->verticalHeader()->setVisible(false);
        cartTable->verticalHeader()->setDefaultSectionSize(34);

        cartLayout->addWidget(cartTable);

        cartButtonsLayout = new QHBoxLayout();
        cartButtonsLayout->setSpacing(8);
        cartButtonsLayout->setObjectName("cartButtonsLayout");
        increaseQtyButton = new QPushButton(cartGroup);
        increaseQtyButton->setObjectName("increaseQtyButton");

        cartButtonsLayout->addWidget(increaseQtyButton);

        decreaseQtyButton = new QPushButton(cartGroup);
        decreaseQtyButton->setObjectName("decreaseQtyButton");

        cartButtonsLayout->addWidget(decreaseQtyButton);

        removeItemButton = new QPushButton(cartGroup);
        removeItemButton->setObjectName("removeItemButton");

        cartButtonsLayout->addWidget(removeItemButton);

        cartSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        cartButtonsLayout->addItem(cartSpacer);

        voidButton = new QPushButton(cartGroup);
        voidButton->setObjectName("voidButton");

        cartButtonsLayout->addWidget(voidButton);


        cartLayout->addLayout(cartButtonsLayout);


        leftLayout->addWidget(cartGroup);


        mainLayout->addLayout(leftLayout);

        rightPanel = new QWidget(checkoutPage);
        rightPanel->setObjectName("rightPanel");
        rightPanel->setMinimumSize(QSize(320, 0));
        rightPanel->setMaximumSize(QSize(340, 16777215));
        rightLayout = new QVBoxLayout(rightPanel);
        rightLayout->setSpacing(6);
        rightLayout->setObjectName("rightLayout");
        rightLayout->setContentsMargins(0, 0, 0, 0);
        discountGroup = new QGroupBox(rightPanel);
        discountGroup->setObjectName("discountGroup");
        discountForm = new QFormLayout(discountGroup);
        discountForm->setObjectName("discountForm");
        discountForm->setHorizontalSpacing(12);
        discountForm->setVerticalSpacing(10);
        discountTypeLabel = new QLabel(discountGroup);
        discountTypeLabel->setObjectName("discountTypeLabel");

        discountForm->setWidget(0, QFormLayout::ItemRole::LabelRole, discountTypeLabel);

        discountTypeCombo = new QComboBox(discountGroup);
        discountTypeCombo->addItem(QString());
        discountTypeCombo->addItem(QString());
        discountTypeCombo->addItem(QString());
        discountTypeCombo->setObjectName("discountTypeCombo");

        discountForm->setWidget(0, QFormLayout::ItemRole::FieldRole, discountTypeCombo);

        discountValueLabel = new QLabel(discountGroup);
        discountValueLabel->setObjectName("discountValueLabel");

        discountForm->setWidget(1, QFormLayout::ItemRole::LabelRole, discountValueLabel);

        discountValueSpin = new QDoubleSpinBox(discountGroup);
        discountValueSpin->setObjectName("discountValueSpin");
        discountValueSpin->setDecimals(2);
        discountValueSpin->setMaximum(100000.000000000000000);

        discountForm->setWidget(1, QFormLayout::ItemRole::FieldRole, discountValueSpin);

        applyDiscountButton = new QPushButton(discountGroup);
        applyDiscountButton->setObjectName("applyDiscountButton");

        discountForm->setWidget(2, QFormLayout::ItemRole::SpanningRole, applyDiscountButton);


        rightLayout->addWidget(discountGroup);

        summaryGroup = new QGroupBox(rightPanel);
        summaryGroup->setObjectName("summaryGroup");
        summaryLayout = new QVBoxLayout(summaryGroup);
        summaryLayout->setSpacing(12);
        summaryLayout->setObjectName("summaryLayout");
        summaryForm = new QFormLayout();
        summaryForm->setObjectName("summaryForm");
        summaryForm->setHorizontalSpacing(16);
        summaryForm->setVerticalSpacing(8);
        summaryForm->setContentsMargins(8, -1, 8, -1);
        itemsTitleLabel = new QLabel(summaryGroup);
        itemsTitleLabel->setObjectName("itemsTitleLabel");

        summaryForm->setWidget(0, QFormLayout::ItemRole::LabelRole, itemsTitleLabel);

        itemsCountLabel = new QLabel(summaryGroup);
        itemsCountLabel->setObjectName("itemsCountLabel");
        itemsCountLabel->setAlignment(Qt::AlignRight|Qt::AlignVCenter);

        summaryForm->setWidget(0, QFormLayout::ItemRole::FieldRole, itemsCountLabel);

        subtotalTitleLabel = new QLabel(summaryGroup);
        subtotalTitleLabel->setObjectName("subtotalTitleLabel");

        summaryForm->setWidget(1, QFormLayout::ItemRole::LabelRole, subtotalTitleLabel);

        subtotalLabel = new QLabel(summaryGroup);
        subtotalLabel->setObjectName("subtotalLabel");
        subtotalLabel->setAlignment(Qt::AlignRight|Qt::AlignVCenter);

        summaryForm->setWidget(1, QFormLayout::ItemRole::FieldRole, subtotalLabel);

        discountTitleLabel = new QLabel(summaryGroup);
        discountTitleLabel->setObjectName("discountTitleLabel");

        summaryForm->setWidget(2, QFormLayout::ItemRole::LabelRole, discountTitleLabel);

        discountLabel = new QLabel(summaryGroup);
        discountLabel->setObjectName("discountLabel");
        discountLabel->setAlignment(Qt::AlignRight|Qt::AlignVCenter);

        summaryForm->setWidget(2, QFormLayout::ItemRole::FieldRole, discountLabel);

        taxTitleLabel = new QLabel(summaryGroup);
        taxTitleLabel->setObjectName("taxTitleLabel");

        summaryForm->setWidget(3, QFormLayout::ItemRole::LabelRole, taxTitleLabel);

        taxLabel = new QLabel(summaryGroup);
        taxLabel->setObjectName("taxLabel");
        taxLabel->setAlignment(Qt::AlignRight|Qt::AlignVCenter);

        summaryForm->setWidget(3, QFormLayout::ItemRole::FieldRole, taxLabel);


        summaryLayout->addLayout(summaryForm);

        totalFrame = new QFrame(summaryGroup);
        totalFrame->setObjectName("totalFrame");
        totalFrame->setFrameShape(QFrame::StyledPanel);
        totalLayout = new QVBoxLayout(totalFrame);
        totalLayout->setObjectName("totalLayout");
        totalTitleLabel = new QLabel(totalFrame);
        totalTitleLabel->setObjectName("totalTitleLabel");
        totalTitleLabel->setAlignment(Qt::AlignCenter);

        totalLayout->addWidget(totalTitleLabel);

        totalValueLabel = new QLabel(totalFrame);
        totalValueLabel->setObjectName("totalValueLabel");
        totalValueLabel->setAlignment(Qt::AlignCenter);

        totalLayout->addWidget(totalValueLabel);


        summaryLayout->addWidget(totalFrame);


        rightLayout->addWidget(summaryGroup);

        payButton = new QPushButton(rightPanel);
        payButton->setObjectName("payButton");
        payButton->setEnabled(false);
        payButton->setMinimumSize(QSize(0, 64));

        rightLayout->addWidget(payButton);

        cancelSaleButton = new QPushButton(rightPanel);
        cancelSaleButton->setObjectName("cancelSaleButton");

        rightLayout->addWidget(cancelSaleButton);

        receiptButton = new QPushButton(rightPanel);
        receiptButton->setObjectName("receiptButton");
        receiptButton->setEnabled(false);

        rightLayout->addWidget(receiptButton);

        rightSpacer = new QSpacerItem(20, 20, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        rightLayout->addItem(rightSpacer);

        statusLabel = new QLabel(rightPanel);
        statusLabel->setObjectName("statusLabel");
        statusLabel->setWordWrap(true);

        rightLayout->addWidget(statusLabel);


        mainLayout->addWidget(rightPanel);

        stackedWidget->addWidget(checkoutPage);
        paymentPage = new QWidget();
        paymentPage->setObjectName("paymentPage");
        paymentPageLayout = new QHBoxLayout(paymentPage);
        paymentPageLayout->setObjectName("paymentPageLayout");
        payLeftSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        paymentPageLayout->addItem(payLeftSpacer);

        paymentContainer = new QWidget(paymentPage);
        paymentContainer->setObjectName("paymentContainer");
        paymentContainer->setMinimumSize(QSize(460, 0));
        paymentContainer->setMaximumSize(QSize(520, 16777215));
        paymentLayout = new QVBoxLayout(paymentContainer);
        paymentLayout->setSpacing(8);
        paymentLayout->setObjectName("paymentLayout");
        paymentLayout->setContentsMargins(0, 0, 0, 0);
        paymentTitleLabel = new QLabel(paymentContainer);
        paymentTitleLabel->setObjectName("paymentTitleLabel");
        paymentTitleLabel->setAlignment(Qt::AlignCenter);

        paymentLayout->addWidget(paymentTitleLabel);

        payDueGroup = new QGroupBox(paymentContainer);
        payDueGroup->setObjectName("payDueGroup");
        payDueLayout = new QVBoxLayout(payDueGroup);
        payDueLayout->setObjectName("payDueLayout");
        payDueValueLabel = new QLabel(payDueGroup);
        payDueValueLabel->setObjectName("payDueValueLabel");
        payDueValueLabel->setAlignment(Qt::AlignCenter);

        payDueLayout->addWidget(payDueValueLabel);


        paymentLayout->addWidget(payDueGroup);

        methodGroup = new QGroupBox(paymentContainer);
        methodGroup->setObjectName("methodGroup");
        methodLayout = new QHBoxLayout(methodGroup);
        methodLayout->setObjectName("methodLayout");
        cashRadio = new QRadioButton(methodGroup);
        cashRadio->setObjectName("cashRadio");
        cashRadio->setChecked(true);

        methodLayout->addWidget(cashRadio);

        cardRadio = new QRadioButton(methodGroup);
        cardRadio->setObjectName("cardRadio");

        methodLayout->addWidget(cardRadio);


        paymentLayout->addWidget(methodGroup);

        cashGroup = new QGroupBox(paymentContainer);
        cashGroup->setObjectName("cashGroup");
        cashLayout = new QVBoxLayout(cashGroup);
        cashLayout->setSpacing(10);
        cashLayout->setObjectName("cashLayout");
        cashForm = new QFormLayout();
        cashForm->setObjectName("cashForm");
        cashForm->setHorizontalSpacing(12);
        cashForm->setVerticalSpacing(10);
        tenderedLabel = new QLabel(cashGroup);
        tenderedLabel->setObjectName("tenderedLabel");

        cashForm->setWidget(0, QFormLayout::ItemRole::LabelRole, tenderedLabel);

        tenderedSpin = new QDoubleSpinBox(cashGroup);
        tenderedSpin->setObjectName("tenderedSpin");
        tenderedSpin->setDecimals(2);
        tenderedSpin->setMaximum(1000000.000000000000000);
        tenderedSpin->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        cashForm->setWidget(0, QFormLayout::ItemRole::FieldRole, tenderedSpin);

        changeLabel = new QLabel(cashGroup);
        changeLabel->setObjectName("changeLabel");

        cashForm->setWidget(1, QFormLayout::ItemRole::LabelRole, changeLabel);

        changeValueLabel = new QLabel(cashGroup);
        changeValueLabel->setObjectName("changeValueLabel");
        changeValueLabel->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        cashForm->setWidget(1, QFormLayout::ItemRole::FieldRole, changeValueLabel);


        cashLayout->addLayout(cashForm);

        quickCashLayout = new QHBoxLayout();
        quickCashLayout->setObjectName("quickCashLayout");
        exactButton = new QPushButton(cashGroup);
        exactButton->setObjectName("exactButton");

        quickCashLayout->addWidget(exactButton);

        cash50Button = new QPushButton(cashGroup);
        cash50Button->setObjectName("cash50Button");

        quickCashLayout->addWidget(cash50Button);

        cash100Button = new QPushButton(cashGroup);
        cash100Button->setObjectName("cash100Button");

        quickCashLayout->addWidget(cash100Button);

        cash200Button = new QPushButton(cashGroup);
        cash200Button->setObjectName("cash200Button");

        quickCashLayout->addWidget(cash200Button);


        cashLayout->addLayout(quickCashLayout);


        paymentLayout->addWidget(cashGroup);

        cardGroup = new QGroupBox(paymentContainer);
        cardGroup->setObjectName("cardGroup");
        cardGroup->setEnabled(false);
        cardForm = new QFormLayout(cardGroup);
        cardForm->setObjectName("cardForm");
        cardLabel = new QLabel(cardGroup);
        cardLabel->setObjectName("cardLabel");

        cardForm->setWidget(0, QFormLayout::ItemRole::LabelRole, cardLabel);

        cardLast4Edit = new QLineEdit(cardGroup);
        cardLast4Edit->setObjectName("cardLast4Edit");
        cardLast4Edit->setMaxLength(4);

        cardForm->setWidget(0, QFormLayout::ItemRole::FieldRole, cardLast4Edit);


        paymentLayout->addWidget(cardGroup);

        paymentErrorLabel = new QLabel(paymentContainer);
        paymentErrorLabel->setObjectName("paymentErrorLabel");
        paymentErrorLabel->setWordWrap(true);

        paymentLayout->addWidget(paymentErrorLabel);

        paymentButtonsLayout = new QHBoxLayout();
        paymentButtonsLayout->setSpacing(10);
        paymentButtonsLayout->setObjectName("paymentButtonsLayout");
        backButton = new QPushButton(paymentContainer);
        backButton->setObjectName("backButton");
        backButton->setMinimumSize(QSize(0, 52));

        paymentButtonsLayout->addWidget(backButton);

        confirmPaymentButton = new QPushButton(paymentContainer);
        confirmPaymentButton->setObjectName("confirmPaymentButton");
        confirmPaymentButton->setEnabled(false);
        confirmPaymentButton->setMinimumSize(QSize(0, 52));

        paymentButtonsLayout->addWidget(confirmPaymentButton);


        paymentLayout->addLayout(paymentButtonsLayout);

        payBottomSpacer = new QSpacerItem(20, 20, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        paymentLayout->addItem(payBottomSpacer);


        paymentPageLayout->addWidget(paymentContainer);

        payRightSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        paymentPageLayout->addItem(payRightSpacer);

        stackedWidget->addWidget(paymentPage);

        rootLayout->addWidget(stackedWidget);

        QWidget::setTabOrder(barcodeEdit, quantitySpin);
        QWidget::setTabOrder(quantitySpin, addButton);
        QWidget::setTabOrder(addButton, cartTable);
        QWidget::setTabOrder(cartTable, increaseQtyButton);
        QWidget::setTabOrder(increaseQtyButton, decreaseQtyButton);
        QWidget::setTabOrder(decreaseQtyButton, removeItemButton);
        QWidget::setTabOrder(removeItemButton, voidButton);
        QWidget::setTabOrder(voidButton, discountTypeCombo);
        QWidget::setTabOrder(discountTypeCombo, discountValueSpin);
        QWidget::setTabOrder(discountValueSpin, applyDiscountButton);
        QWidget::setTabOrder(applyDiscountButton, payButton);
        QWidget::setTabOrder(payButton, cancelSaleButton);
        QWidget::setTabOrder(cancelSaleButton, receiptButton);

        retranslateUi(CheckoutTab);

        stackedWidget->setCurrentIndex(0);
        addButton->setDefault(true);


        QMetaObject::connectSlotsByName(CheckoutTab);
    } // setupUi

    void retranslateUi(QWidget *CheckoutTab)
    {
        CheckoutTab->setWindowTitle(QCoreApplication::translate("CheckoutTab", "Checkout", nullptr));
        brandTitleLabel->setText(QCoreApplication::translate("CheckoutTab", "KMY", nullptr));
        brandSubtitleLabel->setText(QCoreApplication::translate("CheckoutTab", "Supermarket Checkout", nullptr));
        scanGroup->setTitle(QCoreApplication::translate("CheckoutTab", "Scan / Add Item", nullptr));
        barcodeLabel->setText(QCoreApplication::translate("CheckoutTab", "Barcode:", nullptr));
        barcodeEdit->setPlaceholderText(QCoreApplication::translate("CheckoutTab", "Scan or type barcode, then press Enter", nullptr));
        qtyLabel->setText(QCoreApplication::translate("CheckoutTab", "Qty:", nullptr));
        addButton->setText(QCoreApplication::translate("CheckoutTab", "Add to Cart", nullptr));
        cartGroup->setTitle(QCoreApplication::translate("CheckoutTab", "Shopping Cart", nullptr));
        QTableWidgetItem *___qtablewidgetitem = cartTable->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("CheckoutTab", "#", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = cartTable->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("CheckoutTab", "Barcode", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = cartTable->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("CheckoutTab", "Product", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = cartTable->horizontalHeaderItem(3);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("CheckoutTab", "Unit Price", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = cartTable->horizontalHeaderItem(4);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("CheckoutTab", "Qty", nullptr));
        QTableWidgetItem *___qtablewidgetitem5 = cartTable->horizontalHeaderItem(5);
        ___qtablewidgetitem5->setText(QCoreApplication::translate("CheckoutTab", "Discount", nullptr));
        QTableWidgetItem *___qtablewidgetitem6 = cartTable->horizontalHeaderItem(6);
        ___qtablewidgetitem6->setText(QCoreApplication::translate("CheckoutTab", "Line Total", nullptr));
        increaseQtyButton->setText(QCoreApplication::translate("CheckoutTab", "+ Qty", nullptr));
        decreaseQtyButton->setText(QCoreApplication::translate("CheckoutTab", "- Qty", nullptr));
        removeItemButton->setText(QCoreApplication::translate("CheckoutTab", "Remove Item", nullptr));
        voidButton->setText(QCoreApplication::translate("CheckoutTab", "Void Last / Undo", nullptr));
        discountGroup->setTitle(QCoreApplication::translate("CheckoutTab", "Discount", nullptr));
        discountTypeLabel->setText(QCoreApplication::translate("CheckoutTab", "Type:", nullptr));
        discountTypeCombo->setItemText(0, QCoreApplication::translate("CheckoutTab", "None", nullptr));
        discountTypeCombo->setItemText(1, QCoreApplication::translate("CheckoutTab", "Percentage (%)", nullptr));
        discountTypeCombo->setItemText(2, QCoreApplication::translate("CheckoutTab", "Fixed amount", nullptr));

        discountValueLabel->setText(QCoreApplication::translate("CheckoutTab", "Value:", nullptr));
        applyDiscountButton->setText(QCoreApplication::translate("CheckoutTab", "Apply Discount", nullptr));
        summaryGroup->setTitle(QCoreApplication::translate("CheckoutTab", "Order Summary", nullptr));
        itemsTitleLabel->setText(QCoreApplication::translate("CheckoutTab", "Items:", nullptr));
        itemsCountLabel->setText(QCoreApplication::translate("CheckoutTab", "0", nullptr));
        subtotalTitleLabel->setText(QCoreApplication::translate("CheckoutTab", "Subtotal:", nullptr));
        subtotalLabel->setText(QCoreApplication::translate("CheckoutTab", "0.00", nullptr));
        discountTitleLabel->setText(QCoreApplication::translate("CheckoutTab", "Discount:", nullptr));
        discountLabel->setText(QCoreApplication::translate("CheckoutTab", "- 0.00", nullptr));
        taxTitleLabel->setText(QCoreApplication::translate("CheckoutTab", "Tax:", nullptr));
        taxLabel->setText(QCoreApplication::translate("CheckoutTab", "0.00", nullptr));
        totalTitleLabel->setText(QCoreApplication::translate("CheckoutTab", "TOTAL", nullptr));
        totalValueLabel->setText(QCoreApplication::translate("CheckoutTab", "0.00", nullptr));
        payButton->setText(QCoreApplication::translate("CheckoutTab", "PAY", nullptr));
        cancelSaleButton->setText(QCoreApplication::translate("CheckoutTab", "Cancel Sale", nullptr));
        receiptButton->setText(QCoreApplication::translate("CheckoutTab", "Print / View Last Receipt", nullptr));
        statusLabel->setText(QCoreApplication::translate("CheckoutTab", "Ready. Scan an item to start a new sale.", nullptr));
        paymentTitleLabel->setText(QCoreApplication::translate("CheckoutTab", "Payment", nullptr));
        payDueGroup->setTitle(QCoreApplication::translate("CheckoutTab", "Amount Due", nullptr));
        payDueValueLabel->setText(QCoreApplication::translate("CheckoutTab", "0.00", nullptr));
        methodGroup->setTitle(QCoreApplication::translate("CheckoutTab", "Payment Method", nullptr));
        cashRadio->setText(QCoreApplication::translate("CheckoutTab", "Cash", nullptr));
        cardRadio->setText(QCoreApplication::translate("CheckoutTab", "Card", nullptr));
        cashGroup->setTitle(QCoreApplication::translate("CheckoutTab", "Cash", nullptr));
        tenderedLabel->setText(QCoreApplication::translate("CheckoutTab", "Amount received:", nullptr));
        changeLabel->setText(QCoreApplication::translate("CheckoutTab", "Change:", nullptr));
        changeValueLabel->setText(QCoreApplication::translate("CheckoutTab", "0.00", nullptr));
        exactButton->setText(QCoreApplication::translate("CheckoutTab", "Exact", nullptr));
        cash50Button->setText(QCoreApplication::translate("CheckoutTab", "50", nullptr));
        cash100Button->setText(QCoreApplication::translate("CheckoutTab", "100", nullptr));
        cash200Button->setText(QCoreApplication::translate("CheckoutTab", "200", nullptr));
        cardGroup->setTitle(QCoreApplication::translate("CheckoutTab", "Card", nullptr));
        cardLabel->setText(QCoreApplication::translate("CheckoutTab", "Last 4 digits:", nullptr));
        cardLast4Edit->setPlaceholderText(QCoreApplication::translate("CheckoutTab", "1234", nullptr));
        paymentErrorLabel->setText(QString());
        backButton->setText(QCoreApplication::translate("CheckoutTab", "Back to Cart", nullptr));
        confirmPaymentButton->setText(QCoreApplication::translate("CheckoutTab", "Confirm Payment", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CheckoutTab: public Ui_CheckoutTab {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CHECKOUTTAB_H
