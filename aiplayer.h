#ifndef AIPLAYER_H
#define AIPLAYER_H

#include "player.h"
#include <QVector>

enum class DifficultyLevel {
    Easy,
    Medium,
    Hard
};

class AIPlayer : public Player
{
    Q_OBJECT

private:
    DifficultyLevel difficulty;
    QVector<QPoint> lastHits;
    QVector<QPoint> potentialTargets;

public:
    explicit AIPlayer(DifficultyLevel difficulty = DifficultyLevel::Medium,
                      QObject* parent = nullptr);

    QPoint chooseMove(Board* enemyBoard) override;

private:
    QPoint easyMove(Board* enemyBoard);
    QPoint mediumMove(Board* enemyBoard);
    QPoint hardMove(Board* enemyBoard);
    QPoint huntMode(Board* enemyBoard);
    QPoint getRandomValidPoint(Board* enemyBoard);
};

#endif // AIPLAYER_H
