#include "task11widget.h"

#include <QPainter>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QCursor>

#include <QPushButton>
#include <QLabel>
#include <QHBoxLayout>
#include <QVBoxLayout>

static double dist2(const QPointF& a, const QPointF& b){
    double dx=a.x()-b.x();
    double dy=a.y()-b.y();
    return dx*dx+dy*dy;
}

Task11Widget::Task11Widget(QWidget* parent)
    : QWidget(parent)
{
    setFocusPolicy(Qt::StrongFocus);

    btnHull = new QPushButton("Build hull", this);
    btnAddQuery = new QPushButton("Add point", this);
    btnClear = new QPushButton("Clear", this);

    lbl = new QLabel(this);
    lbl->setText("Создай точки множества, затем Build hull");

    auto top = new QHBoxLayout();
    top->addWidget(btnHull);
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

    connect(btnHull, &QPushButton::clicked, this, [this](){
        hull = convexHull(basePts);
        mode = Mode::HullReady;
        hasQuery = false;
        syncUi();
        updateLabel();
        update();
    });

    connect(btnAddQuery, &QPushButton::clicked, this, [this](){
        if (hull.size() < 3) return;
        mode = Mode::PlaceQuery;
        hasQuery = false;
        syncUi();
        updateLabel();
        update();
    });

    connect(btnClear, &QPushButton::clicked, this, [this](){
        basePts.clear();
        hull.clear();
        hasQuery = false;
        mode = Mode::BuildSet;
        syncUi();
        updateLabel();
        update();
    });

    syncUi();
    updateLabel();
}

void Task11Widget::syncUi() {
    btnHull->setEnabled(mode == Mode::BuildSet && basePts.size() >= 3);
    btnAddQuery->setEnabled(mode != Mode::BuildSet && hull.size() >= 3);
}

double Task11Widget::delta() const {
    double dmin = minPairDistance(hull);
    if (dmin <= 0.0) return 0.0;
    return dmin / 10.0;
}

void Task11Widget::updateLabel() {
    if (mode == Mode::BuildSet) {
        lbl->setText("Клики: добавить точки множества → Build hull");
        return;
    }
    if (hull.size() < 3) {
        lbl->setText("Оболочка не построена");
        return;
    }
    if (!hasQuery) {
        if (mode == Mode::PlaceQuery) lbl->setText("Клик: поставить тест-точку (потом можно тащить)");
        else lbl->setText("Нажми Add point для тест-точки");
        return;
    }

    PointPos pos = classifyPointVsConvexPolygon(hull, query, delta());

    if (pos == PointPos::Inside) lbl->setText("Ответ: внутри");
    else if (pos == PointPos::Outside) lbl->setText("Ответ: снаружи");
    else if (pos == PointPos::OnBoundary) lbl->setText("Ответ: на границе");
    else lbl->setText("Ответ: точка близка к границе");
}

bool Task11Widget::pickVertex(const QPointF& mpos, int& kind, int& idx) const {
    const double Rpx = 9.0;
    const double R2 = Rpx*Rpx;

    if (hasQuery) {
        QPointF qp(query.x, query.y);
        if (dist2(qp, mpos) <= R2) {
            kind = 2; idx = 0; return true;
        }
    }

    if (mode == Mode::BuildSet) {
        for (int i=0;i<(int)basePts.size();++i){
            if (dist2(QPointF(basePts[i].x, basePts[i].y), mpos) <= R2) {
                kind = 0; idx = i; return true;
            }
        }
        return false;
    }

    for (int i=0;i<(int)hull.size();++i){
        if (dist2(QPointF(hull[i].x, hull[i].y), mpos) <= R2) {
            kind = 1; idx = i; return true;
        }
    }
    return false;
}

void Task11Widget::mousePressEvent(QMouseEvent* e) {
    if (e->button() != Qt::LeftButton) return;

    int kind=-1, idx=-1;
    if (pickVertex(e->position(), kind, idx)) {
        dragKind = kind;
        dragIdx = idx;
        return;
    }

    if (e->position().y() < 60) return;

    Point p{e->position().x(), e->position().y()};

    if (mode == Mode::BuildSet) {
        basePts.push_back(p);
        syncUi();
        update();
        return;
    }

    if (mode == Mode::PlaceQuery && !hasQuery) {
        query = p;
        hasQuery = true;
        updateLabel();
        update();
        return;
    }
}

void Task11Widget::mouseMoveEvent(QMouseEvent* e) {
    if (dragKind < 0) return;

    Point p{e->position().x(), e->position().y()};

    if (dragKind == 0 && mode == Mode::BuildSet) {
        basePts[dragIdx] = p;
        syncUi();
        update();
        return;
    }

    if (dragKind == 1 && mode != Mode::BuildSet) {
        hull[dragIdx] = p;
        if (mode != Mode::BuildSet) {
            Points tmp = hull;
            hull = convexHull(tmp);
        }
        if (hasQuery) updateLabel();
        update();
        return;
    }

    if (dragKind == 2 && hasQuery) {
        query = p;
        updateLabel();
        update();
        return;
    }
}

void Task11Widget::mouseReleaseEvent(QMouseEvent*) {
    dragKind = -1;
    dragIdx = -1;
}

void Task11Widget::keyPressEvent(QKeyEvent* e) {
    if (e->key() != Qt::Key_Delete && e->key() != Qt::Key_Backspace) return;

    QPointF mp = mapFromGlobal(QCursor::pos());
    int kind=-1, idx=-1;
    if (!pickVertex(mp, kind, idx)) return;

    if (kind == 0 && mode == Mode::BuildSet) {
        basePts.erase(basePts.begin()+idx);
        syncUi();
        update();
        return;
    }

    if (kind == 1 && mode != Mode::BuildSet) {
        hull.erase(hull.begin()+idx);
        if (hull.size() >= 3) hull = convexHull(hull);
        if (hasQuery) updateLabel();
        syncUi();
        update();
        return;
    }

    if (kind == 2) {
        hasQuery = false;
        updateLabel();
        update();
        return;
    }
}

static void drawPoints(QPainter& p, const Points& pts) {
    for (auto& v : pts) p.drawEllipse(QPointF(v.x, v.y), 4, 4);
}

static void drawPolylineClosed(QPainter& p, const Points& pts) {
    int n = (int)pts.size();
    if (n < 2) return;
    for (int i=0;i<n;i++){
        const auto& a = pts[i];
        const auto& b = pts[(i+1)%n];
        p.drawLine(QPointF(a.x,a.y), QPointF(b.x,b.y));
    }
}

void Task11Widget::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    p.setBrush(Qt::NoBrush);

    if (mode == Mode::BuildSet) {
        p.setPen(QPen(Qt::black, 2));
        drawPoints(p, basePts);
        return;
    }

    p.setPen(QPen(Qt::black, 2));
    drawPolylineClosed(p, hull);
    drawPoints(p, hull);

    if (hasQuery) {
        p.setPen(QPen(QColor(20,120,220), 3));
        p.drawEllipse(QPointF(query.x, query.y), 5, 5);

        double d = delta();
        if (d > 0.0) {
            p.setPen(QPen(QColor(20,120,220), 1, Qt::DashLine));
            p.drawEllipse(QPointF(query.x, query.y), d, d);
        }
    }
}
