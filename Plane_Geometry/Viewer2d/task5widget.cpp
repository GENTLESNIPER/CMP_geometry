#include "task5widget.h"

#include <QMouseEvent>
#include <QPainter>
#include <QPushButton>
#include <QLabel>
#include <QHBoxLayout>
#include <QVBoxLayout>

#include "task5.h"

Task5Widget::Task5Widget(QWidget *parent)
    : QWidget(parent),
    m_draggedIndex(-1),
    m_pickRadius(10.0),
    m_hullEnabled(false),
    m_buildButton(new QPushButton("Build hull", this)),
    m_clearButton(new QPushButton("Clear", this)),
    m_infoLabel(new QLabel("Нажмите Build hull чтобы простроить поверхность", this))
{
    setMouseTracking(true);

    auto *controls = new QHBoxLayout;
    controls->addWidget(m_buildButton);
    controls->addWidget(m_clearButton);
    controls->addStretch();
    controls->addWidget(m_infoLabel);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(controls);
    mainLayout->addStretch();
    setLayout(mainLayout);

    connect(m_buildButton, &QPushButton::clicked, this, &Task5Widget::onBuildHull);
    connect(m_clearButton, &QPushButton::clicked, this, &Task5Widget::onClear);
    }

void Task5Widget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton) return;

    QPointF pos = event->pos();
    int idx = findPointNear(pos);

    if (idx >= 0) {
        m_draggedIndex = idx;
    } else {
        m_points.append(pos);
    }

    if (m_hullEnabled) recomputeHull();
    update();
}

void Task5Widget::mouseMoveEvent(QMouseEvent *event)
{
    if (m_draggedIndex < 0) return;

    m_points[m_draggedIndex] = event->pos();

    if (m_hullEnabled) recomputeHull();
    update();
}

void Task5Widget::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) m_draggedIndex = -1;
}

void Task5Widget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.fillRect(rect(), Qt::white);

    if (m_hullEnabled && m_hull.size() >= 2) {
        QPen pen(Qt::black);
        pen.setWidth(2);
        p.setPen(pen);

        for (int i = 0; i < m_hull.size(); ++i) {
            const QPointF &a = m_hull[i];
            const QPointF &b = m_hull[(i + 1) % m_hull.size()];
            p.drawLine(a, b);
        }
    }

    p.setPen(Qt::black);
    p.setBrush(Qt::black);
    for (const QPointF &pt : m_points) {
        p.drawEllipse(pt, 3, 3);
    }
}

void Task5Widget::onBuildHull()
{
    m_hullEnabled = true;
    recomputeHull();
    update();
}

void Task5Widget::onClear()
{
    m_points.clear();
    m_hull.clear();
    m_draggedIndex = -1;
    m_hullEnabled = false;
    update();
}

int Task5Widget::findPointNear(const QPointF &pos) const
{
    double r2 = m_pickRadius * m_pickRadius;

    for (int i = 0; i < m_points.size(); ++i) {
        double dx = m_points[i].x() - pos.x();
        double dy = m_points[i].y() - pos.y();
        if (dx * dx + dy * dy <= r2) return i;
    }
    return -1;
}

void Task5Widget::recomputeHull()
{
    if (!m_hullEnabled) {
        m_hull.clear();
        return;
    }

    if (m_points.size() < 2) {
        m_hull.clear();
        return;
    }

    std::vector<Task5Point> pts;
    pts.reserve(m_points.size());
    for (const QPointF &q : m_points) {
        pts.push_back(Task5Point{q.x(), q.y()});
    }

    std::vector<Task5Point> hull = computeConvexHull(std::move(pts));

    m_hull.clear();
    for (const Task5Point &pt : hull) {
        m_hull.append(QPointF(pt.x, pt.y));
    }
}
