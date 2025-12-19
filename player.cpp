#include "player.h"
#include "shipfactory.h"
#include <cstdlib>
#include <QTime>
#include <QDebug>

Player::Player(bool human, QObject* parent)
    : QObject(parent), isHuman(human)
{
    board = new Board();
}

Player::~Player()
{
    delete board;
}

bool Player::makeMove(const QPoint& point, Board* enemyBoard)
{
    // Простой вызов attack без проверки потопления корабля
    bool shipSunkDummy;
    return enemyBoard->attack(point, shipSunkDummy);
}

void Player::autoPlaceShips()
{
    ShipFactory factory;
    auto ships = factory.createDefaultFleet();

    for (Ship* ship : ships) {
        bool placed = false;
        int attempts = 0;

        while (!placed && attempts < 100) {
            attempts++;

            // Генерируем случайную позицию и ориентацию
            int x = rand() % 10;
            int y = rand() % 10;
            Orientation orientation = (rand() % 2) == 0 ?
                                          Orientation::Horizontal : Orientation::Vertical;

            delete ship;
            ship = new Ship(ship->getSize(), orientation, QPoint(x, y));

            if (board->placeShip(ship)) {
                placed = true;
            }
        }

        if (!placed) {
            qDebug() << "Failed to place ship of size" << ship->getSize();
            delete ship;
        }
    }
}

QPoint Player::chooseMove(Board* enemyBoard)
{
    // Базовая реализация - случайный ход
    int x, y;
    do {
        x = rand() % 10;
        y = rand() % 10;
    } while (enemyBoard->getCellState(x, y) == CellState::Hit ||
             enemyBoard->getCellState(x, y) == CellState::Miss);

    return QPoint(x, y);
}
