#pragma once

#include <QWidget>
#include <QVector>
#include <QPointF>

class QPushButton;
class QLabel;

class Task5Widget : public QWidget
{
    Q_OBJECT

public:
    explicit Task5Widget(QWidget *parent = nullptr);
    ~Task5Widget() override = default;

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private slots:
    void onBuildHull();
    void onClear();

private:
    QVector<QPointF> m_points;
    QVector<QPointF> m_hull;
    int m_draggedIndex;
    double m_pickRadius;

    bool m_hullEnabled;

    QPushButton *m_buildButton;
    QPushButton *m_clearButton;
    QLabel *m_infoLabel;

    int findPointNear(const QPointF &pos) const;
    void recomputeHull();
};
