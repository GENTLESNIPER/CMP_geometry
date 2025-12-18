#pragma once
#include <QWidget>
#include "task10.h"

class QPushButton;
class QRadioButton;
class QButtonGroup;

class Task10Widget : public QWidget {
    Q_OBJECT
public:
    explicit Task10Widget(QWidget* parent=nullptr);

protected:
    void paintEvent(QPaintEvent*) override;
    void mousePressEvent(QMouseEvent*) override;
    void mouseMoveEvent(QMouseEvent*) override;
    void mouseReleaseEvent(QMouseEvent*) override;
    void mouseDoubleClickEvent(QMouseEvent*) override;
    void keyPressEvent(QKeyEvent*) override;

private:
    Polygon A;
    Polygon B;

    Contour building;
    int buildWhich = 0;

    bool lockedA = false;
    bool lockedB = false;

    Polygon R;
    bool hasResult = false;

    QPushButton* btnFinish1 = nullptr;
    QPushButton* btnFinish2 = nullptr;
    QPushButton* btnRun = nullptr;
    QPushButton* btnClear = nullptr;

    QButtonGroup* ops = nullptr;
    QRadioButton* rbInter = nullptr;
    QRadioButton* rbUnion = nullptr;
    QRadioButton* rbDiff = nullptr;

    int dragPoly = -1;
    int dragContour = -1;
    int dragIdx = -1;

    BoolOp currentOp() const;
    void recompute();
    void clearAll();
    void syncUi();
    void invalidateResult();

    bool canAddToA() const;
    bool canAddToB() const;

    void flushBuildingIfClosed();
    bool pickVertex(const QPointF& mpos, int& polyId, int& contourId, int& idx) const;
};
