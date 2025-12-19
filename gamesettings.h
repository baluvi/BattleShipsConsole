#ifndef GAMESETTINGS_H
#define GAMESETTINGS_H

#include <QObject>
#include <QMap>
#include <QString>

class GameSettings
{
private:
    int boardSize;
    QMap<int, int> shipsConfig;
    bool allowAdjacentShips;
    bool showEnemyShips;

public:
    explicit GameSettings();

    int getBoardSize() const { return boardSize; }
    int getShipsCount(int size) const { return shipsConfig.value(size, 0); }

    void setBoardSize(int size) { boardSize = size; }
    void setShipCount(int size, int count) { shipsConfig[size] = count; }

    bool loadFromFile(const QString& filename);
    bool saveToFile(const QString& filename);

    bool getAllowAdjacentShips() const { return allowAdjacentShips; }
    bool getShowEnemyShips() const { return showEnemyShips; }

    void setAllowAdjacentShips(bool allow) { allowAdjacentShips = allow; }
    void setShowEnemyShips(bool show) { showEnemyShips = show; }
};

#endif // GAMESETTINGS_H
