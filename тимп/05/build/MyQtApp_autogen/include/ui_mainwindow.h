/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "imagepreview.h"

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QVBoxLayout *mainLayout;
    QLabel *pathLabel;
    QHBoxLayout *pathLayout;
    QLineEdit *imagePath;
    QPushButton *loadImage;
    QHBoxLayout *cardLayout;
    QPushButton *showCard;
    QLabel *status;
    ImagePreview *preview;

    void setupUi(QWidget *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        mainLayout = new QVBoxLayout(MainWindow);
        mainLayout->setObjectName("mainLayout");
        pathLabel = new QLabel(MainWindow);
        pathLabel->setObjectName("pathLabel");

        mainLayout->addWidget(pathLabel);

        pathLayout = new QHBoxLayout();
        pathLayout->setObjectName("pathLayout");
        imagePath = new QLineEdit(MainWindow);
        imagePath->setObjectName("imagePath");
        imagePath->setClearButtonEnabled(true);

        pathLayout->addWidget(imagePath);

        loadImage = new QPushButton(MainWindow);
        loadImage->setObjectName("loadImage");

        pathLayout->addWidget(loadImage);


        mainLayout->addLayout(pathLayout);

        cardLayout = new QHBoxLayout();
        cardLayout->setObjectName("cardLayout");
        showCard = new QPushButton(MainWindow);
        showCard->setObjectName("showCard");

        cardLayout->addWidget(showCard);

        status = new QLabel(MainWindow);
        status->setObjectName("status");
        status->setTextFormat(Qt::PlainText);
        status->setWordWrap(true);

        cardLayout->addWidget(status);


        mainLayout->addLayout(cardLayout);

        preview = new ImagePreview(MainWindow);
        preview->setObjectName("preview");
        preview->setMinimumSize(QSize(280, 200));

        mainLayout->addWidget(preview);

#if QT_CONFIG(shortcut)
        pathLabel->setBuddy(imagePath);
#endif // QT_CONFIG(shortcut)

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QWidget *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\320\230\320\267\320\276\320\261\321\200\320\260\320\266\320\265\320\275\320\270\321\217 \320\270 \320\276\321\202\320\272\321\200\321\213\321\202\320\272\320\270", nullptr));
        pathLabel->setText(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\273\320\275\321\213\320\271 \320\277\321\203\321\202\321\214 \320\272 \320\270\320\267\320\276\320\261\321\200\320\260\320\266\320\265\320\275\320\270\321\216", nullptr));
        imagePath->setPlaceholderText(QCoreApplication::translate("MainWindow", "/home/user/photo.png", nullptr));
        loadImage->setText(QCoreApplication::translate("MainWindow", "\320\227\320\260\320\263\321\200\321\203\320\267\320\270\321\202\321\214", nullptr));
        showCard->setText(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\272\320\260\320\267\320\260\321\202\321\214 \320\276\321\202\320\272\321\200\321\213\321\202\320\272\321\203", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
