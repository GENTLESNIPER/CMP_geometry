#include "task12widget.h"
#include <QPainter>
#include <QMouseEvent>
#include <QPushButton>
#include <QLabel>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <cmath>

static double sqDist(const Point& a, const Point& b){
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return dx*dx + dy*dy;
}

Task12Widget::Task12Widget(QWidget* parent)
    : QWidget(parent)
{
    setFocusPolicy(Qt::StrongFocus);

    btnFinish   = new QPushButton("Finish polygon", this);
    btnAddQuery = new QPushButton("Add point", this);
    btnClear    = new QPushButton("Clear", this);

    lbl = new QLabel(this);

    auto top = new QHBoxLayout();
    top->addWidget(btnFinish);
    top->addWidget(btnAddQuery);
    top->addWidget(btnClear);
    top->addStretch(1);
    top->addWidget(lbl);

    auto root = new QVBoxLayout(this);
    root->setContentsMargins(8,8,8,8);
    root->setSpacing(6);
    root->addLayout(top);
    root->addStretch(1);
    setLayout(root);

    connect(btnFinish, &QPushButton::clicked, this, [this](){
        if (poly.size() >= 3) mode = Mode::PolyReady;
        hasQuery = false;
        syncUi();
        updateLabel();
        update();
    });

    connect(btnAddQuery, &QPushButton::clicked, this, [this](){
        if (poly.size() < 3) return;
        mode = Mode::PlaceQuery;
        hasQuery = false;
        syncUi();
        updateLabel();
        update();
    });

    connect(btnClear, &QPushButton::clicked, this, [this](){
        poly.clear();
        hasQuery = false;
        mode = Mode::BuildPoly;
        syncUi();
        updateLabel();
        update();
    });

    syncUi();
    updateLabel();
}

void Task12Widget::syncUi() {
    btnFinish->setEnabled(mode == Mode::BuildPoly && poly.size() >= 3);
    btnAddQuery->setEnabled(mode != Mode::BuildPoly && poly.size() >= 3);
}

double Task12Widget::delta() const {
    if (poly.size() < 2) return 5.0;
    double minDist = 1e9;
    for (size_t i=0;i<poly.size();++i){
        for (size_t j=i+1;j<poly.size();++j){
            double d = std::sqrt(sqDist(poly[i], poly[j]));
            if (d < minDist) minDist = d;
        }
    }
    return minDist / 10.0;
}

bool Task12Widget::pickVertex(const QPointF& mpos, int& kind, int& idx) const {
    const double Rpx = 9.0;
    const double R2  = Rpx*Rpx;

    if (hasQuery && sqDist(query, Point{mpos.x(), mpos.y()}) <= R2) {
        kind = 1;
        idx = 0;
        return true;
    }

    for (size_t i=0;i<poly.size();++i){
        if (sqDist(poly[i], Point{mpos.x(), mpos.y()}) <= R2) {
            kind = 0;
            idx = i;
            return true;
        }
    }
    return false;
}

PointPos12 Task12Widget::classifyPoint(const Point& p) const {
    if (poly.size() < 3) return PointPos12::Outside;

    double d = delta();
    // Проверка близости к границе
    for (size_t i=0;i<poly.size();++i){
        const Point& a = poly[i];
        const Point& b = poly[(i+1)%poly.size()];
        if (distanceToSegment(p,a,b) <= d) return PointPos12::CloseToBoundary;
    }

    // Winding number для произвольного полигона
    int wn = 0;
    for (size_t i=0;i<poly.size();++i){
        const Point& a = poly[i];
        const Point& b = poly[(i+1)%poly.size()];
        if (a.y <= p.y){
            if (b.y > p.y && (b.x-a.x)*(p.y-a.y)-(b.y-a.y)*(p.x-a.x) > 0) wn++;
        } else {
            if (b.y <= p.y && (b.x-a.x)*(p.y-a.y)-(b.y-a.y)*(p.x-a.x) < 0) wn--;
        }
    }
    return (wn==0) ? PointPos12::Outside : PointPos12::Inside;
}

double Task12Widget::distanceToSegment(const Point& p, const Point& a, const Point& b) const {
    double dx = b.x - a.x;
    double dy = b.y - a.y;
    if (dx==0 && dy==0) return std::sqrt(sqDist(p,a));
    double t = ((p.x-a.x)*dx + (p.y-a.y)*dy)/(dx*dx+dy*dy);
    t = std::max(0.0,std::min(1.0,t));
    double px = a.x + t*dx;
    double py = a.y + t*dy;
    return std::sqrt((p.x-px)*(p.x-px) + (p.y-py)*(p.y-py));
}

void Task12Widget::updateLabel() {
    if (!hasQuery) {
        lbl->setText("Клик: поставить тест-точку");
        queryColor = Qt::black;
    } else {
        switch(classifyPoint(query)) {
        case PointPos12::Inside: queryColor = Qt::green; break;
        case PointPos12::Outside: queryColor = Qt::red; break;
        case PointPos12::CloseToBoundary: queryColor = Qt::cyan; break;
        case PointPos12::OnBoundary: queryColor = Qt::yellow; break;
        }
        lbl->setText(""); // текст можно убрать, используем цвет
    }
    update();
}

void Task12Widget::mousePressEvent(QMouseEvent* e) {
    if (e->button() != Qt::LeftButton) return;

    int kind=-1, idx=-1;
    if (pickVertex(e->position(), kind, idx)) {
        dragKind = kind;
        dragIdx = idx;
        return;
    }

    if (e->position().y() < 60) return;

    Point p{e->position().x(), e->position().y()};

    if (mode == Mode::BuildPoly) {
        poly.push_back(p);
        syncUi();
        update();
        return;
    }

    if (mode == Mode::PlaceQuery && !hasQuery) {
        query = p;
        hasQuery = true;
        updateLabel();
        return;
    }
}

void Task12Widget::mouseMoveEvent(QMouseEvent* e) {
    if (dragKind<0) return;

    Point p{e->position().x(), e->position().y()};
    if (dragKind==0) poly[dragIdx] = p;
    if (dragKind==1) query = p;

    if (hasQuery) updateLabel();
    update();
}

void Task12Widget::mouseReleaseEvent(QMouseEvent*) {
    dragKind = -1;
    dragIdx = -1;
}

void Task12Widget::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    // Рисуем полигоны
    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(Qt::black,2));
    for (size_t i=0;i<poly.size();++i){
        const Point& a = poly[i];
        const Point& b = poly[(i+1)%poly.size()];
        p.drawLine(QPointF(a.x,a.y), QPointF(b.x,b.y));
    }

    // Рисуем вершины
    p.setBrush(Qt::black);
    for (const auto& v : poly) p.drawEllipse(QPointF(v.x,v.y),4,4);

    // Рисуем тестовую точку
    if (hasQuery){
        p.setBrush(queryColor);
        p.setPen(Qt::NoPen);
        p.drawEllipse(QPointF(query.x,query.y),5,5);
    }
}
