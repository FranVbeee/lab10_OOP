#ifndef VECTORCANVAS_H
#define VECTORCANVAS_H

#include <QWidget>
#include <QList>
#include "vector.h"

class VectorCanvas : public QWidget {
    Q_OBJECT
public:
    explicit VectorCanvas(QWidget *parent = nullptr);
    void addVector(const Vector &v);
    void clearVectors();
    void setOrigin(const QPointF &origin);
    void sumTriangle();
    void sumParallelogram();
    void saveToFile(const QString &filename);
    void loadFromFile(const QString &filename);
    const QList<Vector>& getVectors() const { return vectors; }

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private:
    void drawVector(const Vector &v, const QColor &color);
    void drawSum(const Vector &sum, const QColor &color, bool triangle);

    QList<Vector> vectors;
    QPointF origin;
    QList<Vector> sums; // для отображения результатов сложения (один или два)
};

#endif