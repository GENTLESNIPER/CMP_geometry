#include "task789widget.h"

#include <QMouseEvent>
#include <QPainter>
#include <QPushButton>
#include <QRadioButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLineF>

#include "task789.h"

Task789Widget::Task789Widget(QWidget *parent)
    : QWidget(parent),
    m_buildingFirst(true),
    m_buildingSecond(false),
    m_poly1Frozen(false),
    m_poly2Frozen(false),
    m_dragIndex(-1),
    m_dragWhich(0),
    m_pickRadius(10.0)
{
    m_btnFinish1 = new QPushButton("Finish 1", this);
    m_btnFinish2 = new QPushButton("Finish 2", this);
    m_btnRun     = new QPushButton("Run", this);
    m_btnClear   = new QPushButton("Clear", this);

    m_rbInter = new QRadioButton("Inter", this);
    m_rbUnion = new QRadioButton("Union", this);
    m_rbDiff  = new QRadioButton("Diff", this);
    m_rbInter->setChecked(true);

    auto *row = new QHBoxLayout;
    row->addWidget(m_btnFinish1);
    row->addWidget(m_btnFinish2);
    row->addWidget(m_rbInter);
    row->addWidget(m_rbUnion);
    row->addWidget(m_rbDiff);
    row->addWidget(m_btnRun);
    row->addWidget(m_btnClear);
    row->addStretch();

    auto *lay = new QVBoxLayout(this);
    lay->addLayout(row);
    lay->addStretch();
    setLayout(lay);

    setMouseTracking(true);

    connect(m_btnFinish1, &QPushButton::clicked, this, &Task789Widget::finishPoly1);
    connect(m_btnFinish2, &QPushButton::clicked, this, &Task789Widget::finishPoly2);
    connect(m_btnRun,     &QPushButton::clicked, this, &Task789Widget::runOp);
    connect(m_btnClear,   &QPushButton::clicked, this, &Task789Widget::clearAll);

    updateUi();
}

int Task789Widget::pickPoint(const QVector<QPointF>& poly, const QPointF& p) const
{
    for (int i = 0; i < poly.size(); ++i) {
        if (QLineF(poly[i], p).length() <= m_pickRadius)
            return i;
    }
    return -1;
}

void Task789Widget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton) return;

    QPointF p = event->pos();

    int i1 = pickPoint(m_poly1, p);
    if (i1 >= 0) { m_dragIndex = i1; m_dragWhich = 1; return; }

    int i2 = pickPoint(m_poly2, p);
    if (i2 >= 0) { m_dragIndex = i2; m_dragWhich = 2; return; }

    if (m_buildingFirst && !m_poly1Frozen) {
        m_poly1.push_back(p);
        updateUi();
        update();
        return;
    }

    if (m_buildingSecond && !m_poly2Frozen) {
        m_poly2.push_back(p);
        updateUi();
        update();
        return;
    }
}

void Task789Widget::mouseMoveEvent(QMouseEvent *event)
{
    if (m_dragIndex < 0) return;

    QPointF p = event->pos();

    if (m_dragWhich == 1 && m_dragIndex < m_poly1.size()) {
        m_poly1[m_dragIndex] = p;
        if (m_poly1Frozen) rebuildHull1();
    } else if (m_dragWhich == 2 && m_dragIndex < m_poly2.size()) {
        m_poly2[m_dragIndex] = p;
        if (m_poly2Frozen) rebuildHull2();
    }

    update();
}

void Task789Widget::mouseReleaseEvent(QMouseEvent *)
{
    m_dragIndex = -1;
    m_dragWhich = 0;
}

void Task789Widget::rebuildHull1()
{
    std::vector<Task789Point> pts;
    pts.reserve(m_poly1.size());
    for (const auto& q : m_poly1) pts.push_back({q.x(), q.y()});
    auto h = task789ConvexHull(std::move(pts));
    m_poly1.clear();
    for (const auto& v : h) m_poly1.push_back(QPointF(v.x, v.y));
}

void Task789Widget::rebuildHull2()
{
    std::vector<Task789Point> pts;
    pts.reserve(m_poly2.size());
    for (const auto& q : m_poly2) pts.push_back({q.x(), q.y()});
    auto h = task789ConvexHull(std::move(pts));
    m_poly2.clear();
    for (const auto& v : h) m_poly2.push_back(QPointF(v.x, v.y));
}

void Task789Widget::finishPoly1()
{
    if (m_poly1.size() < 3) return;

    rebuildHull1();
    m_poly1Frozen = true;
    m_buildingFirst = false;
    m_buildingSecond = true;

    m_result.clear();
    m_intersection.clear();
    updateUi();
    update();
}

void Task789Widget::finishPoly2()
{
    if (m_poly2.size() < 3) return;

    rebuildHull2();
    m_poly2Frozen = true;
    m_buildingSecond = false;

    m_result.clear();
    m_intersection.clear();
    updateUi();
    update();
}

void Task789Widget::runOp()
{
    if (!m_poly1Frozen || !m_poly2Frozen) return;
    if (m_poly1.size() < 3 || m_poly2.size() < 3) return;

    std::vector<Task789Point> a, b;
    a.reserve(m_poly1.size());
    b.reserve(m_poly2.size());
    for (const auto& q : m_poly1) a.push_back({q.x(), q.y()});
    for (const auto& q : m_poly2) b.push_back({q.x(), q.y()});

    m_result.clear();
    m_intersection.clear();

    if (m_rbInter->isChecked()) {
        auto res = task789IntersectionConvex(a, b);
        for (const auto& v : res) m_result.push_back(QPointF(v.x, v.y));
    } else if (m_rbUnion->isChecked()) {
        auto res = task789UnionApprox(a, b);
        for (const auto& v : res) m_result.push_back(QPointF(v.x, v.y));
    } else {
        auto inter = task789IntersectionConvex(a, b);
        for (const auto& v : inter) m_intersection.push_back(QPointF(v.x, v.y));
        for (const auto& q : m_poly1) m_result.push_back(q); // Diff рисуем как A с вырезанным пересечением
    }

    update();
}

void Task789Widget::clearAll()
{
    m_poly1.clear();
    m_poly2.clear();
    m_result.clear();
    m_intersection.clear();

    m_buildingFirst = true;
    m_buildingSecond = false;

    m_poly1Frozen = false;
    m_poly2Frozen = false;

    m_dragIndex = -1;
    m_dragWhich = 0;

    updateUi();
    update();
}

void Task789Widget::updateUi()
{
    m_btnFinish1->setEnabled(m_buildingFirst && !m_poly1Frozen && m_poly1.size() >= 3);
    m_btnFinish2->setEnabled(m_buildingSecond && !m_poly2Frozen && m_poly2.size() >= 3);
    m_btnRun->setEnabled(m_poly1Frozen && m_poly2Frozen);
}

void Task789Widget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    p.setPen(Qt::black);
    p.setBrush(Qt::black);

    for (const auto& pt : m_poly1) p.drawEllipse(pt, 3, 3);
    if (m_poly1.size() >= 2) {
        for (int i = 0; i < m_poly1.size(); ++i)
            p.drawLine(m_poly1[i], m_poly1[(i + 1) % m_poly1.size()]);
    }

    for (const auto& pt : m_poly2) p.drawEllipse(pt, 3, 3);
    if (m_poly2.size() >= 2) {
        for (int i = 0; i < m_poly2.size(); ++i)
            p.drawLine(m_poly2[i], m_poly2[(i + 1) % m_poly2.size()]);
    }

    if (m_rbInter->isChecked() && m_result.size() >= 3) {
        QColor c = Qt::red;
        p.setPen(QPen(c, 2));
        p.setBrush(QColor(c.red(), c.green(), c.blue(), 70));
        p.drawPolygon(m_result);
    } else if (m_rbUnion->isChecked() && m_result.size() >= 3) {
        QColor c = Qt::darkGreen;
        p.setPen(QPen(c, 2));
        p.setBrush(QColor(c.red(), c.green(), c.blue(), 70));
        p.drawPolygon(m_result);
    } else if (m_rbDiff->isChecked() && m_result.size() >= 3) {
        QColor c = Qt::darkMagenta;
        p.setPen(QPen(c, 2));
        p.setBrush(QColor(c.red(), c.green(), c.blue(), 70));
        p.drawPolygon(m_result);

        if (m_intersection.size() >= 3) {
            QColor bg = palette().window().color();
            p.setPen(Qt::NoPen);
            p.setBrush(bg);
            p.drawPolygon(m_intersection);

            p.setPen(QPen(c, 2));
            p.setBrush(Qt::NoBrush);
            p.drawPolygon(m_intersection);
        }
    }
}
