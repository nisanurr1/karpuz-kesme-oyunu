/********************************************************************************
** Form generated from reading UI file 'baslangic.ui'
**
** Created by: Qt User Interface Compiler version 6.8.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_BASLANGIC_H
#define UI_BASLANGIC_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_baslangic
{
public:
    QWidget *centralwidget;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *baslangic)
    {
        if (baslangic->objectName().isEmpty())
            baslangic->setObjectName("baslangic");
        baslangic->resize(1117, 622);
        centralwidget = new QWidget(baslangic);
        centralwidget->setObjectName("centralwidget");
        baslangic->setCentralWidget(centralwidget);
        menubar = new QMenuBar(baslangic);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1117, 26));
        baslangic->setMenuBar(menubar);
        statusbar = new QStatusBar(baslangic);
        statusbar->setObjectName("statusbar");
        baslangic->setStatusBar(statusbar);

        retranslateUi(baslangic);

        QMetaObject::connectSlotsByName(baslangic);
    } // setupUi

    void retranslateUi(QMainWindow *baslangic)
    {
        baslangic->setWindowTitle(QCoreApplication::translate("baslangic", "MainWindow", nullptr));
    } // retranslateUi

};

namespace Ui {
    class baslangic: public Ui_baslangic {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_BASLANGIC_H
