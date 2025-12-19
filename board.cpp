#include "board.h"
#include <QDebug>
#include <QTextStream>
#include <QChar>
#include <iostream>

Board::Board(QObject* parent) : QObject(parent)
{
    reset();
}

Board::~Board()
{
    for (Ship* ship : ships) {
        delete ship;
    }
    ships.clear();
}

void Board::reset()
{
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            cells[i][j] = CellState::Empty;
        }
    }

    for (Ship* ship : ships) {
        delete ship;
    }
    ships.clear();
}

bool Board::isValidPlacement(Ship* ship) const
{
    const auto& coords = ship->getCoordinates();

    // Check boundaries
    for (const QPoint& coord : coords) {
        if (coord.x() < 0 || coord.x() >= BOARD_SIZE ||
            coord.y() < 0 || coord.y() >= BOARD_SIZE) {
            return false;
        }
    }

    // Check intersection with other ships
    for (const QPoint& coord : coords) {
        for (int dx = -1; dx <= 1; ++dx) {
            for (int dy = -1; dy <= 1; ++dy) {
                int nx = coord.x() + dx;
                int ny = coord.y() + dy;

                if (nx >= 0 && nx < BOARD_SIZE && ny >= 0 && ny < BOARD_SIZE) {
                    if (cells[nx][ny] == CellState::ShipCell) {
                        return false;
                    }
                }
            }
        }
    }

    return true;
}

bool Board::placeShip(Ship* ship)
{
    if (!isValidPlacement(ship)) {
        return false;
    }

    const auto& coords = ship->getCoordinates();
    for (const QPoint& coord : coords) {
        cells[coord.x()][coord.y()] = CellState::ShipCell;
    }

    ships.append(ship);
    markForbiddenCells(ship);
    return true;
}

void Board::markForbiddenCells(const Ship* ship)
{
    const auto& coords = ship->getCoordinates();
    for (const QPoint& coord : coords) {
        for (int dx = -1; dx <= 1; ++dx) {
            for (int dy = -1; dy <= 1; ++dy) {
                int nx = coord.x() + dx;
                int ny = coord.y() + dy;

                if (nx >= 0 && nx < BOARD_SIZE && ny >= 0 && ny < BOARD_SIZE) {
                    if (cells[nx][ny] == CellState::Empty) {
                        cells[nx][ny] = CellState::Forbidden;
                    }
                }
            }
        }
    }
}

bool Board::attack(const QPoint& point, bool& shipSunk)
{
    int x = point.x();
    int y = point.y();
    shipSunk = false;

    if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE) {
        return false;
    }

    if (cells[x][y] == CellState::ShipCell) {
        cells[x][y] = CellState::Hit;

        // Находим корабль и регистрируем попадание
        for (Ship* ship : ships) {
            if (ship->isHit(point)) {
                ship->hit(point);
                // Проверяем, был ли корабль потоплен
                if (ship->isSunk()) {
                    shipSunk = true;
                }
                return true;
            }
        }
    } else if (cells[x][y] == CellState::Empty || cells[x][y] == CellState::Forbidden) {
        cells[x][y] = CellState::Miss;
    }

    return false;
}

Ship* Board::findShipAt(const QPoint& point)
{
    for (Ship* ship : ships) {
        if (ship->isHit(point)) {
            return ship;
        }
    }
    return nullptr;
}

bool Board::isAllSunk() const
{
    for (const Ship* ship : ships) {
        if (!ship->isSunk()) {
            return false;
        }
    }
    return true;
}

CellState Board::getCellState(int x, int y) const
{
    if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE) {
        return CellState::Empty;
    }
    return cells[x][y];
}

void Board::print(bool showShips, const char* color) const
{
    using namespace std;

    // Print column letters with color
    cout << color << "   ";
    for (int col = 0; col < BOARD_SIZE; ++col) {
        cout << " " << char('A' + col) << " ";
    }
    cout << "\033[0m" << endl;

    // Print rows
    for (int row = 0; row < BOARD_SIZE; ++row) {
        cout << color << (row + 1 < 10 ? " " : "") << row + 1 << " " << "\033[0m";

        for (int col = 0; col < BOARD_SIZE; ++col) {
            CellState state = cells[col][row];
            char symbol;
            const char* cellColor = "\033[0m";

            switch (state) {
            case CellState::Empty:
                symbol = '.';
                cellColor = "\033[37m"; // White
                break;
            case CellState::ShipCell:
                symbol = showShips ? 'S' : '.';
                cellColor = showShips ? "\033[32m" : "\033[37m"; // Green if showing ships
                break;
            case CellState::Hit:
                symbol = 'X';
                cellColor = "\033[31m"; // Red
                break;
            case CellState::Miss:
                symbol = 'O';
                cellColor = "\033[34m"; // Blue
                break;
            case CellState::Forbidden:
                symbol = showShips ? '.' : '.';
                cellColor = showShips ? "\033[37m" : "\033[37m"; // Cyan if showing
                break;
            }

            cout << cellColor << "[" << symbol << "]" << "\033[0m";
        }
        cout << endl;
    }
}
