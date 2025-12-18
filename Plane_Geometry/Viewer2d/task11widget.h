#pragma once
#include <QWidget>
#include "task11.h"

class QPushButton;
class QLabel;

class Task11Widget : public QWidget {
    Q_OBJECT
public:
    explicit Task11Widget(QWidget* parent=nullptr);

protected:
    void paintEvent(QPaintEvent*) override;
    void mousePressEvent(QMouseEvent*) override;
    void mouseMoveEvent(QMouseEvent*) override;
    void mouseReleaseEvent(QMouseEvent*) override;
    void keyPressEvent(QKeyEvent*) override;

private:
    enum class Mode { BuildSet, HullReady, PlaceQuery };

    Mode mode = Mode::BuildSet;

    Points basePts;
    Points hull;

    bool hasQuery = false;
    Point query;

    int dragKind = -1;
    int dragIdx = -1;

    QPushButton* btnHull = nullptr;
    QPushButton* btnAddQuery = nullptr;
    QPushButton* btnClear = nullptr;

    QLabel* lbl = nullptr;

    void syncUi();
    void updateLabel();

    double delta() const;

    bool pickVertex(const QPointF& mpos, int& kind, int& idx) const;
};
