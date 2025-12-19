#include "gamesettings.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>

GameSettings::GameSettings()
    : boardSize(10), allowAdjacentShips(false), showEnemyShips(false)
{
    // Стандартные настройки
    setShipCount(4, 1);
    setShipCount(3, 2);
    setShipCount(2, 3);
    setShipCount(1, 4);
}

bool GameSettings::loadFromFile(const QString& filename)
{
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Failed to open settings file:" << filename;
        return false;
    }

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList parts = line.split('=');
        if (parts.size() == 2) {
            QString key = parts[0].trimmed();
            QString value = parts[1].trimmed();

            if (key == "boardSize") {
                boardSize = value.toInt();
            } else if (key == "allowAdjacentShips") {
                allowAdjacentShips = (value.toLower() == "true");
            } else if (key == "showEnemyShips") {
                showEnemyShips = (value.toLower() == "true");
            } else if (key.startsWith("ship_")) {
                int size = key.mid(5).toInt();
                int count = value.toInt();
                shipsConfig[size] = count;
            }
        }
    }

    file.close();
    return true;
}

bool GameSettings::saveToFile(const QString& filename)
{
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "Failed to create settings file:" << filename;
        return false;
    }

    QTextStream out(&file);
    out << "boardSize=" << boardSize << "\n";
    out << "allowAdjacentShips=" << (allowAdjacentShips ? "true" : "false") << "\n";
    out << "showEnemyShips=" << (showEnemyShips ? "true" : "false") << "\n";

    QMapIterator<int, int> it(shipsConfig);
    while (it.hasNext()) {
        it.next();
        out << "ship_" << it.key() << "=" << it.value() << "\n";
    }

    file.close();
    return true;
}
