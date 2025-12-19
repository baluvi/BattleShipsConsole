#ifndef SHIP_H
#define SHIP_H

#include <QObject>
#include <QPoint>
#include <QVector>

enum class Orientation {
    Horizontal,
    Vertical
};

class Ship : public QObject
{
    Q_OBJECT

private:
    int size;
    Orientation orientation;
    QVector<QPoint> coordinates;
    QVector<bool> hits;

public:
    Ship(int size, Orientation orientation, const QPoint& startPos, QObject* parent = nullptr);

    bool isHit(const QPoint& point) const;
    bool isSunk() const;
    void hit(const QPoint& point);

    int getSize() const { return size; }
    Orientation getOrientation() const { return orientation; }
    const QVector<QPoint>& getCoordinates() const { return coordinates; }
};

#endif // SHIP_H
