/********************************************************************************
** Form generated from reading UI file 'task3widget.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TASK3WIDGET_H
#define UI_TASK3WIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_task3widget
{
public:

    void setupUi(QWidget *task3widget)
    {
        if (task3widget->objectName().isEmpty())
            task3widget->setObjectName("task3widget");
        task3widget->resize(390, 308);

        retranslateUi(task3widget);

        QMetaObject::connectSlotsByName(task3widget);
    } // setupUi

    void retranslateUi(QWidget *task3widget)
    {
        task3widget->setWindowTitle(QCoreApplication::translate("task3widget", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class task3widget: public Ui_task3widget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TASK3WIDGET_H
