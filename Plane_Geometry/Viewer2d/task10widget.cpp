#include "task10widget.h"

#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QCursor>

#include <QPushButton>
#include <QRadioButton>
#include <QButtonGroup>
#include <QHBoxLayout>
#include <QVBoxLayout>

static double dist2(const QPointF& a, const QPointF& b){
    double dx=a.x()-b.x();
    double dy=a.y()-b.y();
    return dx*dx+dy*dy;
}

Task10Widget::Task10Widget(QWidget* parent)
    : QWidget(parent)
{
    setFocusPolicy(Qt::StrongFocus);

    btnFinish1 = new QPushButton("Finish 1", this);
    btnFinish2 = new QPushButton("Finish 2", this);
    btnRun     = new QPushButton("Run", this);
    btnClear   = new QPushButton("Clear", this);

    rbInter = new QRadioButton("Inter", this);
    rbUnion = new QRadioButton("Union", this);
    rbDiff  = new QRadioButton("Diff", this);
    rbInter->setChecked(true);

    ops = new QButtonGroup(this);
    ops->addButton(rbInter);
    ops->addButton(rbUnion);
    ops->addButton(rbDiff);

    auto top = new QHBoxLayout();
    top->addWidget(btnFinish1);
    top->addWidget(btnFinish2);
    top->addSpacing(12);
    top->addWidget(rbInter);
    top->addWidget(rbUnion);
    top->addWidget(rbDiff);
    top->addStretch(1);
    top->addWidget(btnRun);
    top->addWidget(btnClear);

    auto root = new QVBoxLayout(this);
    root->setContentsMargins(8,8,8,8);
    root->setSpacing(6);
    root->addLayout(top);
    root->addStretch(1);
    setLayout(root);

    connect(btnFinish1, &QPushButton::clicked, this, [this](){
        flushBuildingIfClosed();
        if (!lockedA && !A.empty()) lockedA = true;
        if (lockedA) buildWhich = 1;
        invalidateResult();
        syncUi();
        update();
    });

    connect(btnFinish2, &QPushButton::clicked, this, [this](){
        flushBuildingIfClosed();
        if (lockedA && !lockedB && !B.empty()) lockedB = true;
        invalidateResult();
        syncUi();
        update();
    });

    connect(btnRun, &QPushButton::clicked, this, [this](){
        recompute();
        update();
    });

    connect(btnClear, &QPushButton::clicked, this, [this](){
        clearAll();
        syncUi();
        update();
    });

    syncUi();
}

BoolOp Task10Widget::currentOp() const {
    if (rbUnion->isChecked()) return BoolOp::Union;
    if (rbDiff->isChecked())  return BoolOp::Difference;
    return BoolOp::Intersection;
}

bool Task10Widget::canAddToA() const {
    return !lockedA;
}

bool Task10Widget::canAddToB() const {
    return lockedA && !lockedB;
}

void Task10Widget::invalidateResult() {
    R.clear();
    hasResult = false;
}

void Task10Widget::recompute() {
    R.clear();
    hasResult = false;
    if (!(lockedA && lockedB)) return;
    if (A.empty() || B.empty()) return;
    R = booleanOp(A, B, currentOp());
    hasResult = true;
}

void Task10Widget::clearAll() {
    A.clear();
    B.clear();
    building.clear();
    R.clear();
    hasResult = false;
    lockedA = false;
    lockedB = false;
    buildWhich = 0;
    dragPoly = dragContour = dragIdx = -1;
}

void Task10Widget::syncUi() {
    btnFinish1->setEnabled(!lockedA && (building.size() >= 3 || !A.empty()));
    btnFinish2->setEnabled(lockedA && !lockedB && (building.size() >= 3 || !B.empty()));
    btnRun->setEnabled(lockedA && lockedB && !A.empty() && !B.empty());
}

void Task10Widget::flushBuildingIfClosed() {
    if (building.size() < 3) { building.clear(); return; }
    if (buildWhich == 0 && !lockedA) A.push_back(building);
    if (buildWhich == 1 && !lockedB) B.push_back(building);
    building.clear();
}

bool Task10Widget::pickVertex(const QPointF& mpos, int& polyId, int& contourId, int& idx) const {
    const double Rpx = 9.0;
    const double R2 = Rpx*Rpx;

    for (int ci=0; ci<(int)A.size(); ++ci){
        const auto& c = A[ci];
        for (int i=0;i<(int)c.size();++i){
            if (dist2(QPointF(c[i].x,c[i].y), mpos) <= R2) {
                polyId = 0; contourId = ci; idx = i; return true;
            }
        }
    }
    for (int ci=0; ci<(int)B.size(); ++ci){
        const auto& c = B[ci];
        for (int i=0;i<(int)c.size();++i){
            if (dist2(QPointF(c[i].x,c[i].y), mpos) <= R2) {
                polyId = 1; contourId = ci; idx = i; return true;
            }
        }
    }
    return false;
}

void Task10Widget::mousePressEvent(QMouseEvent* e) {
    if (e->button() != Qt::LeftButton) return;

    int pid=-1, cid=-1, i=-1;
    if (pickVertex(e->position(), pid, cid, i)) {
        dragPoly = pid;
        dragContour = cid;
        dragIdx = i;
        return;
    }

    if (e->position().y() < 70) return;

    Point p{e->position().x(), e->position().y()};

    if (canAddToA() && buildWhich == 0) {
        building.push_back(p);
        syncUi();
        update();
        return;
    }
    if (canAddToB() && buildWhich == 1) {
        building.push_back(p);
        syncUi();
        update();
        return;
    }
}

void Task10Widget::mouseDoubleClickEvent(QMouseEvent* e) {
    if (e->button() != Qt::LeftButton) return;
    flushBuildingIfClosed();
    invalidateResult();
    syncUi();
    update();
}

void Task10Widget::mouseMoveEvent(QMouseEvent* e) {
    if (dragPoly < 0) return;
    Point p{e->position().x(), e->position().y()};

    if (dragPoly == 0) A[dragContour][dragIdx] = p;
    else B[dragContour][dragIdx] = p;

    invalidateResult();
    syncUi();
    update();
}

void Task10Widget::mouseReleaseEvent(QMouseEvent*) {
    dragPoly = dragContour = dragIdx = -1;
}

void Task10Widget::keyPressEvent(QKeyEvent* e) {
    if (e->key() != Qt::Key_Delete && e->key() != Qt::Key_Backspace) return;

    QPointF mp = mapFromGlobal(QCursor::pos());
    int pid=-1,cid=-1,idx=-1;
    if (!pickVertex(mp,pid,cid,idx)) return;

    if (pid == 0) {
        auto& c = A[cid];
        c.erase(c.begin()+idx);
        if (c.size() < 3) A.erase(A.begin()+cid);
        if (A.empty()) lockedA = false, buildWhich = 0;
    } else {
        auto& c = B[cid];
        c.erase(c.begin()+idx);
        if (c.size() < 3) B.erase(B.begin()+cid);
        if (B.empty()) lockedB = false;
    }

    invalidateResult();
    syncUi();
    update();
}

static void drawPolygonFill(QPainter& p, const Polygon& poly) {
    if (poly.empty()) return;
    QPainterPath path;
    path.setFillRule(Qt::WindingFill);
    for (const auto& c : poly) {
        if (c.size() < 3) continue;
        QPainterPath sub;
        sub.moveTo(c[0].x, c[0].y);
        for (int i=1;i<(int)c.size();++i) sub.lineTo(c[i].x, c[i].y);
        sub.closeSubpath();
        path.addPath(sub);
    }
    p.drawPath(path);
}

static void drawPolygonWire(QPainter& p, const Polygon& poly) {
    for (const auto& c : poly) {
        if (c.size() < 2) continue;
        QPainterPath path;
        path.moveTo(c[0].x, c[0].y);
        for (int i=1;i<(int)c.size();++i) path.lineTo(c[i].x, c[i].y);
        if (c.size() >= 3) path.closeSubpath();
        p.drawPath(path);
        for (const auto& v : c)
            p.drawEllipse(QPointF(v.x, v.y), 4, 4);
    }
}

void Task10Widget::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    if (hasResult) {
        p.setPen(Qt::NoPen);
        p.setBrush(QBrush(QColor(40,160,90,110)));
        drawPolygonFill(p, R);
    }

    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(Qt::black, 2));
    drawPolygonWire(p, A);
    drawPolygonWire(p, B);

    if (!building.empty()) {
        p.setPen(QPen(QColor(120,120,120), 2, Qt::DashLine));
        for (int i=0;i+1<(int)building.size();++i) {
            p.drawLine(QPointF(building[i].x, building[i].y),
                       QPointF(building[i+1].x, building[i+1].y));
            p.drawEllipse(QPointF(building[i].x, building[i].y), 4, 4);
        }
        p.drawEllipse(QPointF(building.back().x, building.back().y), 4, 4);
    }
}
