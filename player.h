#ifndef PLAYER_H
#define PLAYER_H

#include <QObject>
#include <QPoint>
#include "board.h"

class Player : public QObject
{
    Q_OBJECT

protected:
    Board* board;
    bool isHuman;

public:
    explicit Player(bool human = true, QObject* parent = nullptr);
    virtual ~Player();

    Board* getBoard() const { return board; }
    virtual bool makeMove(const QPoint& point, Board* enemyBoard); // Убираем shipSunk параметр
    void autoPlaceShips();
    bool isHumanPlayer() const { return isHuman; }

    // For AI can override
    virtual QPoint chooseMove(Board* enemyBoard);
};

#endif // PLAYER_H
