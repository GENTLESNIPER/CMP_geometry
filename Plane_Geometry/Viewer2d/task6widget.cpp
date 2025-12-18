#include "task6widget.h"

#include <QMouseEvent>
#include <QPainter>
#include <QHBoxLayout>
#include <QVBoxLayout>

#include "task6.h"

Task6Widget::Task6Widget(QWidget *parent)
    : QWidget(parent),
    m_draggedIndex(-1),
    m_pickRadius(10.0),
    m_hasTriangulation(false),
    m_runButton(new QPushButton("Run Delaunay", this)),
    m_clearButton(new QPushButton("Clear", this)),
    m_onlineCheck(new QCheckBox("Online", this)),
    m_infoLabel(new QLabel("Нажмите Run Delaunay чтобы построить триангуляцию.", this))
{
    setMouseTracking(true);

    auto *controls = new QHBoxLayout;
    controls->addWidget(m_runButton);
    controls->addWidget(m_clearButton);
    controls->addWidget(m_onlineCheck);
    controls->addStretch();
    controls->addWidget(m_infoLabel);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(controls);
    mainLayout->addStretch();
    setLayout(mainLayout);

    // вычислим высоту панели управления
    m_buttonPanelHeight = 50;

    connect(m_runButton, &QPushButton::clicked, this, &Task6Widget::onTriangulate);
    connect(m_clearButton, &QPushButton::clicked, this, &Task6Widget::onClear);
}

void Task6Widget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton) return;

    QPointF pos = event->pos() - QPointF(0, m_buttonPanelHeight); // смещаем на панель
    int idx = findPointNear(pos);

    if (idx >= 0) {
        m_draggedIndex = idx;
    } else {
        m_points.push_back(pos);  // <-- заменили append на push_back
        if (m_hasTriangulation && m_onlineCheck->isChecked())
            recomputeTriangulation();
    }

    update();
}


void Task6Widget::mouseMoveEvent(QMouseEvent *event)
{
    if (m_draggedIndex < 0) return;

    m_points[m_draggedIndex] = event->pos() - QPointF(0, m_buttonPanelHeight);

    if (m_hasTriangulation && m_onlineCheck->isChecked())
        recomputeTriangulation();

    update();
}

void Task6Widget::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
        m_draggedIndex = -1;
}

void Task6Widget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.fillRect(rect(), Qt::white);
    p.setRenderHint(QPainter::Antialiasing, true);

    // рисуем треугольники
    if (m_hasTriangulation && !m_tris.empty()) {
        QPen pen(Qt::blue);
        pen.setWidth(2);
        p.setPen(pen);

        for (const auto &t : m_tris) {
            QPointF a = m_points[t[0]] + QPointF(0, m_buttonPanelHeight);
            QPointF b = m_points[t[1]] + QPointF(0, m_buttonPanelHeight);
            QPointF c = m_points[t[2]] + QPointF(0, m_buttonPanelHeight);

            p.drawLine(a, b);
            p.drawLine(b, c);
            p.drawLine(c, a);
        }
    }

    // рисуем точки
    p.setPen(Qt::red);
    p.setBrush(Qt::red);
    for (const QPointF &pt : m_points) {
        QPointF pos = pt + QPointF(0, m_buttonPanelHeight);
        p.drawEllipse(pos, 4, 4);
    }
}

void Task6Widget::onTriangulate()
{
    recomputeTriangulation();
    m_hasTriangulation = true;
    update();
}

void Task6Widget::onClear()
{
    m_points.clear();
    m_tris.clear();
    m_draggedIndex = -1;
    m_hasTriangulation = false;
    m_infoLabel->setText("Нажмите Run Delaunay чтобы построить триангуляцию.");
    update();
}

int Task6Widget::findPointNear(const QPointF &pos) const
{
    double r2 = m_pickRadius * m_pickRadius;
    for (int i = 0; i < m_points.size(); ++i) {
        double dx = m_points[i].x() - pos.x();
        double dy = m_points[i].y() - pos.y();
        if (dx*dx + dy*dy <= r2) return i;
    }
    return -1;
}

void Task6Widget::recomputeTriangulation()
{
    if (m_points.size() < 3) {
        m_tris.clear();
        m_infoLabel->setText(QString("points=%1 tris=%2").arg(m_points.size()).arg(0));
        return;
    }

    std::vector<Task6Point> pts;
    pts.reserve(m_points.size());
    for (const QPointF &q : m_points)
        pts.push_back(Task6Point{q.x(), q.y()});

    m_tris = delaunayTriangulation(pts);
    m_infoLabel->setText(QString("points=%1 tris=%2").arg(m_points.size()).arg((int)m_tris.size()));
}
