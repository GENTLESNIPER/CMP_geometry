#pragma once

#include <QWidget>

class QLineEdit;
class QLabel;
class QPushButton;

class Task3Widget : public QWidget
{
    Q_OBJECT

public:
    explicit Task3Widget(QWidget *parent = nullptr);
    ~Task3Widget() override = default;

private slots:
    void onComputeClicked();

private:
    // поля ввода
    QLineEdit *leAx;
    QLineEdit *leAy;
    QLineEdit *leBx;
    QLineEdit *leBy;
    QLineEdit *lePx;
    QLineEdit *lePy;

    // кнопка и результат
    QPushButton *btnCompute;
    QLabel *labelResult;
};
