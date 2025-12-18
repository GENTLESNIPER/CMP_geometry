#pragma once
#include <QWidget>
#include <vector>
#include <QColor>
#include "point.h"

class QPushButton;
class QLabel;

enum class PointPos12 { Inside, Outside, OnBoundary, CloseToBoundary };

class Task12Widget : public QWidget {
    Q_OBJECT
public:
    explicit Task12Widget(QWidget* parent=nullptr);

protected:
    void paintEvent(QPaintEvent*) override;
    void mousePressEvent(QMouseEvent*) override;
    void mouseMoveEvent(QMouseEvent*) override;
    void mouseReleaseEvent(QMouseEvent*) override;

private:
    enum class Mode { BuildPoly, PolyReady, PlaceQuery };

    Mode mode = Mode::BuildPoly;

    std::vector<Point> poly;
    bool hasQuery = false;
    Point query{0,0};

    int dragKind = -1; // 0 - вершина полигона, 1 - тест точка
    int dragIdx  = -1;

    QPushButton* btnFinish = nullptr;
    QPushButton* btnAddQuery = nullptr;
    QPushButton* btnClear = nullptr;
    QLabel* lbl = nullptr;

    QColor queryColor = Qt::black;

    void syncUi();
    void updateLabel();
    double delta() const;

    bool pickVertex(const QPointF& mpos, int& kind, int& idx) const;

    // Функции для классификации точки
    PointPos12 classifyPoint(const Point& p) const;
    double distanceToSegment(const Point& p, const Point& a, const Point& b) const;
};
