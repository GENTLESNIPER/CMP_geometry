#pragma once

#include <QWidget>
#include <QPushButton>
#include <QCheckBox>
#include <QLabel>
#include <QPointF>
#include <vector>
#include <array>
#include "task6.h"

class Task6Widget : public QWidget
{
    Q_OBJECT

public:
    explicit Task6Widget(QWidget *parent = nullptr);

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private slots:
    void onTriangulate();   // слот для кнопки Run Delaunay
    void onClear();         // слот для кнопки Clear

private:
    void recomputeTriangulation();      // пересчёт триангуляции для всех точек
    int findPointNear(const QPointF &pos) const; // поиск точки рядом для перетаскивания

    std::vector<QPointF> m_points;                     // точки на поле
    std::vector<std::array<int, 3>> m_tris;           // треугольники (индексы точек)
    int m_draggedIndex;                                // индекс точки, которую тянем мышью
    double m_pickRadius;                               // радиус выбора точки
    bool m_hasTriangulation;                           // флаг, построена ли триангуляция
    int m_buttonPanelHeight;                            // высота панели кнопок

    QPushButton* m_runButton;
    QPushButton* m_clearButton;
    QCheckBox* m_onlineCheck;
    QLabel* m_infoLabel;
};
