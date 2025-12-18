#include "task3widget.h"

#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QGridLayout>
#include <QVBoxLayout>

#include "point.h"
#include "task1.h"   // или "geometry.h" — где объявлен pointRelativeToSegment

Task3Widget::Task3Widget(QWidget *parent)
    : QWidget(parent)
{
    // Создаём виджеты
    auto *labelAx = new QLabel("A.x", this);
    auto *labelAy = new QLabel("A.y", this);
    auto *labelBx = new QLabel("B.x", this);
    auto *labelBy = new QLabel("B.y", this);
    auto *labelPx = new QLabel("P.x", this);
    auto *labelPy = new QLabel("P.y", this);

    leAx = new QLineEdit(this);
    leAy = new QLineEdit(this);
    leBx = new QLineEdit(this);
    leBy = new QLineEdit(this);
    lePx = new QLineEdit(this);
    lePy = new QLineEdit(this);

    btnCompute   = new QPushButton("Вычислить", this);
    labelResult  = new QLabel("Результат:", this);

    // Сетка для подписей и полей
    auto *grid = new QGridLayout;
    grid->addWidget(labelAx, 0, 0);
    grid->addWidget(leAx,    0, 1);
    grid->addWidget(labelAy, 1, 0);
    grid->addWidget(leAy,    1, 1);

    grid->addWidget(labelBx, 2, 0);
    grid->addWidget(leBx,    2, 1);
    grid->addWidget(labelBy, 3, 0);
    grid->addWidget(leBy,    3, 1);

    grid->addWidget(labelPx, 4, 0);
    grid->addWidget(lePx,    4, 1);
    grid->addWidget(labelPy, 5, 0);
    grid->addWidget(lePy,    5, 1);

    // Общий вертикальный layout
    auto *v = new QVBoxLayout(this);
    v->addLayout(grid);
    v->addWidget(btnCompute);
    v->addWidget(labelResult);
    v->addStretch();

    setLayout(v);
    setWindowTitle("Задача 3: точка и отрезок (ввод с клавиатуры)");

    connect(btnCompute, &QPushButton::clicked,
            this, &Task3Widget::onComputeClicked);
}

void Task3Widget::onComputeClicked()
{
    bool ok1, ok2, ok3, ok4, ok5, ok6;

    double Ax = leAx->text().toDouble(&ok1);
    double Ay = leAy->text().toDouble(&ok2);
    double Bx = leBx->text().toDouble(&ok3);
    double By = leBy->text().toDouble(&ok4);
    double Px = lePx->text().toDouble(&ok5);
    double Py = lePy->text().toDouble(&ok6);

    if (!(ok1 && ok2 && ok3 && ok4 && ok5 && ok6)) {
        labelResult->setText("Результат: ошибка ввода");
        return;
    }

    Point A{Ax, Ay};
    Point B{Bx, By};
    Point P{Px, Py};

    int res = pointRelativeToSegment(A, B, P);

    labelResult->setText(
        QString("Результат: %1 (1 слева, -1 справа, 0 на отрезке)").arg(res)
        );
}
