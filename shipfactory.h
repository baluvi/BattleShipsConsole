#ifndef SHIPFACTORY_H
#define SHIPFACTORY_H

#include <QObject>
#include <QVector>
#include "ship.h"

class ShipFactory
{
public:
    ShipFactory();

    Ship* createShip(int size, Orientation orientation, const QPoint& startPos);
    QVector<Ship*> createDefaultFleet();
    Ship* createRandomShip(int size);
    bool isValidShipSize(int size) const;
};

#endif // SHIPFACTORY_H
