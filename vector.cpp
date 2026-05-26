#include "vector.h"
#include <cmath>

Vector::Vector(double x, double y) : x(x), y(y) {}

Vector Vector::addTriangle(const Vector &other) const {
    return Vector(x + other.x, y + other.y);
}

Vector Vector::addParallelogram(const Vector &other) const {
    // Сумма координат – та же, но в UI будет показано по-разному
    return Vector(x + other.x, y + other.y);
}

void Vector::draw(QPainter *painter, const QPointF &origin, const QColor &color) const {
    painter->setPen(QPen(color, 2));
    painter->drawLine(origin, QPointF(origin.x() + x, origin.y() - y));
}