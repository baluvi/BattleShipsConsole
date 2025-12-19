#include "aiplayer.h"
#include <cstdlib>  // Добавлено для rand()
#include <QDebug>

AIPlayer::AIPlayer(DifficultyLevel difficulty, QObject* parent)
    : Player(false, parent), difficulty(difficulty)
{
}

QPoint AIPlayer::chooseMove(Board* enemyBoard)
{
    switch (difficulty) {
    case DifficultyLevel::Easy:
        return easyMove(enemyBoard);
    case DifficultyLevel::Medium:
        return mediumMove(enemyBoard);
    case DifficultyLevel::Hard:
        return hardMove(enemyBoard);
    default:
        return getRandomValidPoint(enemyBoard);
    }
}

QPoint AIPlayer::easyMove(Board* enemyBoard)
{
    // Простой ИИ - случайные выстрелы
    return getRandomValidPoint(enemyBoard);
}

QPoint AIPlayer::mediumMove(Board* enemyBoard)
{
    // Средний ИИ - иногда использует стратегию
    if (rand() % 100 < 70) {  // Используем rand()
        return getRandomValidPoint(enemyBoard);
    } else {
        return huntMode(enemyBoard);
    }
}

QPoint AIPlayer::hardMove(Board* enemyBoard)
{
    // Сложный ИИ - всегда использует стратегию
    if (!lastHits.isEmpty()) {
        return huntMode(enemyBoard);
    }
    return getRandomValidPoint(enemyBoard);
}

QPoint AIPlayer::huntMode(Board* enemyBoard)
{
    // Режим преследования - стреляем вокруг последнего попадания
    if (!lastHits.isEmpty()) {
        QPoint lastHit = lastHits.last();

        // Проверяем соседние клетки
        QVector<QPoint> directions = {
            QPoint(1, 0), QPoint(-1, 0), QPoint(0, 1), QPoint(0, -1)
    };

    for (const QPoint& dir : directions) {
        QPoint target = lastHit + dir;

        if (target.x() >= 0 && target.x() < 10 &&
            target.y() >= 0 && target.y() < 10) {

            CellState state = enemyBoard->getCellState(target.x(), target.y());
            if (state != CellState::Hit && state != CellState::Miss) {
                return target;
            }
        }
    }
}

return getRandomValidPoint(enemyBoard);
}

QPoint AIPlayer::getRandomValidPoint(Board* enemyBoard)
{
    int x, y;
    do {
        x = rand() % 10;  // Используем rand()
        y = rand() % 10;
    } while (enemyBoard->getCellState(x, y) == CellState::Hit ||
             enemyBoard->getCellState(x, y) == CellState::Miss);

    return QPoint(x, y);
}
