/********************************************************************************
** Form generated from reading UI file 'GeoJumpDialog.ui'
**
** Created by: Qt User Interface Compiler version 5.15.11
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_GEOJUMPDIALOG_H
#define UI_GEOJUMPDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_GeoJumpDialog
{
public:
    QWidget *formLayoutWidget;
    QFormLayout *formLayout_2;
    QLabel *lat;
    QLineEdit *LatEdit;
    QLabel *long_2;
    QLineEdit *LongEdit;
    QPushButton *btnCancel;
    QPushButton *btnOk;

    void setupUi(QDialog *GeoJumpDialog)
    {
        if (GeoJumpDialog->objectName().isEmpty())
            GeoJumpDialog->setObjectName(QString::fromUtf8("GeoJumpDialog"));
        GeoJumpDialog->resize(450, 300);
        formLayoutWidget = new QWidget(GeoJumpDialog);
        formLayoutWidget->setObjectName(QString::fromUtf8("formLayoutWidget"));
        formLayoutWidget->setGeometry(QRect(130, 70, 168, 131));
        formLayout_2 = new QFormLayout(formLayoutWidget);
        formLayout_2->setObjectName(QString::fromUtf8("formLayout_2"));
        formLayout_2->setContentsMargins(0, 0, 0, 0);
        lat = new QLabel(formLayoutWidget);
        lat->setObjectName(QString::fromUtf8("lat"));

        formLayout_2->setWidget(0, QFormLayout::LabelRole, lat);

        LatEdit = new QLineEdit(formLayoutWidget);
        LatEdit->setObjectName(QString::fromUtf8("LatEdit"));

        formLayout_2->setWidget(0, QFormLayout::FieldRole, LatEdit);

        long_2 = new QLabel(formLayoutWidget);
        long_2->setObjectName(QString::fromUtf8("long_2"));

        formLayout_2->setWidget(1, QFormLayout::LabelRole, long_2);

        LongEdit = new QLineEdit(formLayoutWidget);
        LongEdit->setObjectName(QString::fromUtf8("LongEdit"));

        formLayout_2->setWidget(1, QFormLayout::FieldRole, LongEdit);

        btnCancel = new QPushButton(formLayoutWidget);
        btnCancel->setObjectName(QString::fromUtf8("btnCancel"));

        formLayout_2->setWidget(3, QFormLayout::FieldRole, btnCancel);

        btnOk = new QPushButton(formLayoutWidget);
        btnOk->setObjectName(QString::fromUtf8("btnOk"));

        formLayout_2->setWidget(3, QFormLayout::LabelRole, btnOk);


        retranslateUi(GeoJumpDialog);

        QMetaObject::connectSlotsByName(GeoJumpDialog);
    } // setupUi

    void retranslateUi(QDialog *GeoJumpDialog)
    {
        GeoJumpDialog->setWindowTitle(QCoreApplication::translate("GeoJumpDialog", "Dialog", nullptr));
        lat->setText(QCoreApplication::translate("GeoJumpDialog", "Latitude", nullptr));
        long_2->setText(QCoreApplication::translate("GeoJumpDialog", "Longitude", nullptr));
        btnCancel->setText(QCoreApplication::translate("GeoJumpDialog", "Cancel", nullptr));
        btnOk->setText(QCoreApplication::translate("GeoJumpDialog", "Ok", nullptr));
    } // retranslateUi

};

namespace Ui {
    class GeoJumpDialog: public Ui_GeoJumpDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_GEOJUMPDIALOG_H
