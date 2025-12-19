#include "ship.h"

Ship::Ship(int size, Orientation orientation, const QPoint& startPos, QObject* parent)
    : QObject(parent), size(size), orientation(orientation)
{
    coordinates.reserve(size);
    hits = QVector<bool>(size, false);

    for (int i = 0; i < size; ++i) {
        if (orientation == Orientation::Horizontal) {
            coordinates.append(QPoint(startPos.x() + i, startPos.y()));
        } else {
            coordinates.append(QPoint(startPos.x(), startPos.y() + i));
        }
    }
}

bool Ship::isHit(const QPoint& point) const
{
    for (const QPoint& coord : coordinates) {
        if (coord == point) {
            return true;
        }
    }
    return false;
}

bool Ship::isSunk() const
{
    for (bool hit : hits) {
        if (!hit) return false;
    }
    return true;
}

void Ship::hit(const QPoint& point)
{
    for (int i = 0; i < coordinates.size(); ++i) {
        if (coordinates[i] == point) {
            hits[i] = true;
            return;
        }
    }
}
