#include "vectorcanvas.h"
#include <QPainter>
#include <QMouseEvent>
#include <QFile>
#include <QTextStream>
#include <QDebug>

VectorCanvas::VectorCanvas(QWidget *parent) : QWidget(parent), origin(400, 300) {
    setFixedSize(800, 600);
    setStyleSheet("background-color: white;");
}

void VectorCanvas::addVector(const Vector &v) {
    vectors.append(v);
    sums.clear();
    update();
}

void VectorCanvas::clearVectors() {
    vectors.clear();
    sums.clear();
    update();
}

void VectorCanvas::setOrigin(const QPointF &origin) {
    this->origin = origin;
    update();
}

void VectorCanvas::sumTriangle() {
    if (vectors.size() < 2) return;
    Vector sum = vectors[0].addTriangle(vectors[1]);
    sums.clear();
    sums.append(sum);
    update();
}

void VectorCanvas::sumParallelogram() {
    if (vectors.size() < 2) return;
    Vector sum = vectors[0].addParallelogram(vectors[1]);
    sums.clear();
    sums.append(sum);
    update();
}

void VectorCanvas::saveToFile(const QString &filename) {
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly)) return;
    QTextStream out(&file);
    out << vectors.size() << "\n";
    for (const Vector &v : vectors) {
        out << v.getX() << " " << v.getY() << "\n";
    }
    file.close();
}

void VectorCanvas::loadFromFile(const QString &filename) {
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly)) return;
    QTextStream in(&file);
    int n;
    in >> n;
    vectors.clear();
    for (int i = 0; i < n; ++i) {
        double x, y;
        in >> x >> y;
        vectors.append(Vector(x, y));
    }
    sums.clear();
    update();
}

void VectorCanvas::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    // Оси
    painter.setPen(QPen(Qt::gray, 1));
    painter.drawLine(0, origin.y(), width(), origin.y());
    painter.drawLine(origin.x(), 0, origin.x(), height());
    // Векторы
    for (const Vector &v : vectors) {
        v.draw(&painter, origin, Qt::blue);
    }
    // Суммы (результат сложения)
    for (const Vector &sum : sums) {
        sum.draw(&painter, origin, Qt::red);
    }
}

void VectorCanvas::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        setOrigin(event->pos());
    }
}