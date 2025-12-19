#include "shipfactory.h"
#include <cstdlib>  // Добавлено для rand()

ShipFactory::ShipFactory()
{
}

Ship* ShipFactory::createShip(int size, Orientation orientation, const QPoint& startPos)
{
    return new Ship(size, orientation, startPos);
}

QVector<Ship*> ShipFactory::createDefaultFleet()
{
    QVector<Ship*> fleet;

    // Стандартный набор кораблей
    fleet.append(createShip(4, Orientation::Horizontal, QPoint(0, 0)));
    fleet.append(createShip(3, Orientation::Horizontal, QPoint(0, 0)));
    fleet.append(createShip(3, Orientation::Horizontal, QPoint(0, 0)));
    fleet.append(createShip(2, Orientation::Horizontal, QPoint(0, 0)));
    fleet.append(createShip(2, Orientation::Horizontal, QPoint(0, 0)));
    fleet.append(createShip(2, Orientation::Horizontal, QPoint(0, 0)));
    fleet.append(createShip(1, Orientation::Horizontal, QPoint(0, 0)));
    fleet.append(createShip(1, Orientation::Horizontal, QPoint(0, 0)));
    fleet.append(createShip(1, Orientation::Horizontal, QPoint(0, 0)));
    fleet.append(createShip(1, Orientation::Horizontal, QPoint(0, 0)));

    return fleet;
}

Ship* ShipFactory::createRandomShip(int size)
{
    int x = rand() % 10;  // Используем rand()
    int y = rand() % 10;
    Orientation orientation = (rand() % 2) == 0 ?
                                  Orientation::Horizontal : Orientation::Vertical;

    return createShip(size, orientation, QPoint(x, y));
}

bool ShipFactory::isValidShipSize(int size) const
{
    return size >= 1 && size <= 4;
}
