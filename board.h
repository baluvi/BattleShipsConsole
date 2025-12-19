#ifndef BOARD_H
#define BOARD_H

#include <QObject>
#include <QVector>
#include <QPoint>
#include "ship.h"

enum class CellState {
    Empty,
    ShipCell,
    Hit,
    Miss,
    Forbidden
};

class Board : public QObject
{
    Q_OBJECT

private:
    static const int BOARD_SIZE = 10;
    CellState cells[BOARD_SIZE][BOARD_SIZE];
    QVector<Ship*> ships;

public:
    explicit Board(QObject* parent = nullptr);
    ~Board();

    bool placeShip(Ship* ship);
    bool attack(const QPoint& point, bool& shipSunk);
    bool isAllSunk() const;
    CellState getCellState(int x, int y) const;
    bool isValidPlacement(Ship* ship) const;
    void reset();
    void print(bool showShips, const char* color = "\033[0m") const;

    int getSize() const { return BOARD_SIZE; }

private:
    void markForbiddenCells(const Ship* ship);
    Ship* findShipAt(const QPoint& point);
};

#endif // BOARD_H
