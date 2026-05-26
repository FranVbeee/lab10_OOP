#ifndef VECTOR_H
#define VECTOR_H

#include <QPointF>
#include <QPainter>

class Vector {
public:
    Vector(double x = 0, double y = 0);
    Vector addTriangle(const Vector &other) const;
    Vector addParallelogram(const Vector &other) const;
    void draw(QPainter *painter, const QPointF &origin, const QColor &color) const;
    double getX() const { return x; }
    double getY() const { return y; }
    void setX(double x) { this->x = x; }
    void setY(double y) { this->y = y; }
private:
    double x, y;
};
#endif