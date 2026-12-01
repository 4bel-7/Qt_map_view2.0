/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.15.11
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_QGISmap
{
public:
    QAction *actionNew;
    QAction *actionOpen;
    QAction *actionExit;
    QAction *actionPoint;
    QAction *actionLine;
    QAction *actionPolygon;
    QAction *actionGoTo;
    QAction *action;
    QAction *actionSave;
    QAction *actionCreateLayer;
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout_2;
    QGridLayout *gridLayout;
    QPushButton *FitScreen;
    QSpacerItem *horizontalSpacer;
    QPushButton *RotateRIGHT;
    QPushButton *NORTH;
    QPushButton *RotateLEFT;
    QPushButton *ZoomOUT;
    QPushButton *ZoomIN;
    QVBoxLayout *verticalLayout;
    QMenuBar *menubar;
    QMenu *menuFile;
    QMenu *menuDigitize;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *QGISmap)
    {
        if (QGISmap->objectName().isEmpty())
            QGISmap->setObjectName(QString::fromUtf8("QGISmap"));
        QGISmap->resize(1032, 600);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/North.png"), QSize(), QIcon::Normal, QIcon::Off);
        QGISmap->setWindowIcon(icon);
        actionNew = new QAction(QGISmap);
        actionNew->setObjectName(QString::fromUtf8("actionNew"));
        actionOpen = new QAction(QGISmap);
        actionOpen->setObjectName(QString::fromUtf8("actionOpen"));
        actionExit = new QAction(QGISmap);
        actionExit->setObjectName(QString::fromUtf8("actionExit"));
        actionPoint = new QAction(QGISmap);
        actionPoint->setObjectName(QString::fromUtf8("actionPoint"));
        actionLine = new QAction(QGISmap);
        actionLine->setObjectName(QString::fromUtf8("actionLine"));
        actionPolygon = new QAction(QGISmap);
        actionPolygon->setObjectName(QString::fromUtf8("actionPolygon"));
        actionGoTo = new QAction(QGISmap);
        actionGoTo->setObjectName(QString::fromUtf8("actionGoTo"));
        action = new QAction(QGISmap);
        action->setObjectName(QString::fromUtf8("action"));
        actionSave = new QAction(QGISmap);
        actionSave->setObjectName(QString::fromUtf8("actionSave"));
        actionCreateLayer = new QAction(QGISmap);
        actionCreateLayer->setObjectName(QString::fromUtf8("actionCreateLayer"));
        centralwidget = new QWidget(QGISmap);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        verticalLayout_2 = new QVBoxLayout(centralwidget);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(2, 2, 2, 2);
        gridLayout = new QGridLayout();
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        FitScreen = new QPushButton(centralwidget);
        FitScreen->setObjectName(QString::fromUtf8("FitScreen"));
        FitScreen->setMinimumSize(QSize(60, 32));
        FitScreen->setMaximumSize(QSize(60, 32));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/icons8-full-screen-50.png"), QSize(), QIcon::Normal, QIcon::Off);
        FitScreen->setIcon(icon1);
        FitScreen->setIconSize(QSize(18, 18));

        gridLayout->addWidget(FitScreen, 0, 2, 1, 1);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout->addItem(horizontalSpacer, 0, 6, 1, 1);

        RotateRIGHT = new QPushButton(centralwidget);
        RotateRIGHT->setObjectName(QString::fromUtf8("RotateRIGHT"));
        RotateRIGHT->setMinimumSize(QSize(60, 32));
        RotateRIGHT->setMaximumSize(QSize(60, 32));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/rotateright.png"), QSize(), QIcon::Normal, QIcon::Off);
        RotateRIGHT->setIcon(icon2);
        RotateRIGHT->setIconSize(QSize(18, 18));

        gridLayout->addWidget(RotateRIGHT, 0, 5, 1, 1);

        NORTH = new QPushButton(centralwidget);
        NORTH->setObjectName(QString::fromUtf8("NORTH"));
        NORTH->setMinimumSize(QSize(60, 32));
        NORTH->setMaximumSize(QSize(60, 32));
        NORTH->setIcon(icon);
        NORTH->setIconSize(QSize(18, 18));

        gridLayout->addWidget(NORTH, 0, 3, 1, 1);

        RotateLEFT = new QPushButton(centralwidget);
        RotateLEFT->setObjectName(QString::fromUtf8("RotateLEFT"));
        RotateLEFT->setMinimumSize(QSize(60, 32));
        RotateLEFT->setMaximumSize(QSize(60, 32));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/rotateleft.png"), QSize(), QIcon::Normal, QIcon::Off);
        RotateLEFT->setIcon(icon3);
        RotateLEFT->setIconSize(QSize(18, 18));

        gridLayout->addWidget(RotateLEFT, 0, 4, 1, 1);

        ZoomOUT = new QPushButton(centralwidget);
        ZoomOUT->setObjectName(QString::fromUtf8("ZoomOUT"));
        ZoomOUT->setMinimumSize(QSize(60, 32));
        ZoomOUT->setMaximumSize(QSize(60, 32));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/icons8-zoom-out-64.png"), QSize(), QIcon::Normal, QIcon::Off);
        ZoomOUT->setIcon(icon4);
        ZoomOUT->setIconSize(QSize(18, 18));

        gridLayout->addWidget(ZoomOUT, 0, 1, 1, 1);

        ZoomIN = new QPushButton(centralwidget);
        ZoomIN->setObjectName(QString::fromUtf8("ZoomIN"));
        ZoomIN->setMinimumSize(QSize(60, 32));
        ZoomIN->setMaximumSize(QSize(60, 32));
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/icons8-zoom-in-64.png"), QSize(), QIcon::Normal, QIcon::Off);
        ZoomIN->setIcon(icon5);
        ZoomIN->setIconSize(QSize(18, 18));

        gridLayout->addWidget(ZoomIN, 0, 0, 1, 1);


        verticalLayout_2->addLayout(gridLayout);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));

        verticalLayout_2->addLayout(verticalLayout);

        QGISmap->setCentralWidget(centralwidget);
        menubar = new QMenuBar(QGISmap);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 1032, 21));
        menuFile = new QMenu(menubar);
        menuFile->setObjectName(QString::fromUtf8("menuFile"));
        menuDigitize = new QMenu(menubar);
        menuDigitize->setObjectName(QString::fromUtf8("menuDigitize"));
        QGISmap->setMenuBar(menubar);
        statusbar = new QStatusBar(QGISmap);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        QGISmap->setStatusBar(statusbar);

        menubar->addAction(menuFile->menuAction());
        menubar->addAction(menuDigitize->menuAction());
        menuFile->addAction(actionNew);
        menuFile->addAction(actionOpen);
        menuFile->addAction(actionSave);
        menuFile->addAction(actionCreateLayer);
        menuFile->addAction(actionExit);
        menuDigitize->addAction(actionPoint);
        menuDigitize->addAction(actionLine);
        menuDigitize->addAction(actionPolygon);

        retranslateUi(QGISmap);

        QMetaObject::connectSlotsByName(QGISmap);
    } // setupUi

    void retranslateUi(QMainWindow *QGISmap)
    {
        QGISmap->setWindowTitle(QCoreApplication::translate("QGISmap", "QGISmap", nullptr));
        actionNew->setText(QCoreApplication::translate("QGISmap", "New", nullptr));
        actionOpen->setText(QCoreApplication::translate("QGISmap", "Open", nullptr));
        actionExit->setText(QCoreApplication::translate("QGISmap", "Exit", nullptr));
        actionPoint->setText(QCoreApplication::translate("QGISmap", "Point", nullptr));
        actionLine->setText(QCoreApplication::translate("QGISmap", "Line", nullptr));
        actionPolygon->setText(QCoreApplication::translate("QGISmap", "Polygon", nullptr));
        actionGoTo->setText(QCoreApplication::translate("QGISmap", "Go to Coordinates", nullptr));
        action->setText(QCoreApplication::translate("QGISmap", "Pan", nullptr));
        actionSave->setText(QCoreApplication::translate("QGISmap", "Save", nullptr));
        actionCreateLayer->setText(QCoreApplication::translate("QGISmap", " Vector Layer", nullptr));
        FitScreen->setText(QString());
        RotateRIGHT->setText(QString());
        NORTH->setText(QString());
        RotateLEFT->setText(QString());
        ZoomOUT->setText(QString());
        ZoomIN->setText(QString());
        menuFile->setTitle(QCoreApplication::translate("QGISmap", "&File", nullptr));
        menuDigitize->setTitle(QCoreApplication::translate("QGISmap", "Digitize", nullptr));
    } // retranslateUi

};

namespace Ui {
    class QGISmap: public Ui_QGISmap {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
