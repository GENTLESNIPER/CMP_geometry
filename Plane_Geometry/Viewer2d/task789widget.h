#pragma once

#include <QWidget>
#include <QVector>
#include <QPointF>

class QPushButton;
class QRadioButton;

class Task789Widget : public QWidget
{
    Q_OBJECT

public:
    explicit Task789Widget(QWidget *parent = nullptr);
    ~Task789Widget() override = default;

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private slots:
    void finishPoly1();
    void finishPoly2();
    void runOp();
    void clearAll();

private:
    QVector<QPointF> m_poly1;
    QVector<QPointF> m_poly2;

    QVector<QPointF> m_result;
    QVector<QPointF> m_intersection;   // для Diff

    bool m_buildingFirst;
    bool m_buildingSecond;
    bool m_poly1Frozen;
    bool m_poly2Frozen;

    int m_dragIndex;
    int m_dragWhich;
    double m_pickRadius;

    QPushButton *m_btnFinish1;
    QPushButton *m_btnFinish2;
    QPushButton *m_btnRun;
    QPushButton *m_btnClear;

    QRadioButton *m_rbInter;
    QRadioButton *m_rbUnion;
    QRadioButton *m_rbDiff;

    void updateUi();
    void rebuildHull1();
    void rebuildHull2();
    int pickPoint(const QVector<QPointF>& poly, const QPointF& p) const;
};
