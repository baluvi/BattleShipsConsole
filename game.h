#ifndef GAME_H
#define GAME_H

#include <QObject>
#include "player.h"
#include "aiplayer.h"
#include "gamesettings.h"

class Game : public QObject
{
    Q_OBJECT

private:
    Player* player1;
    Player* player2;
    Player* currentPlayer;
    Player* otherPlayer;
    GameSettings settings;

public:
    explicit Game(const GameSettings& settings, QObject* parent = nullptr);
    ~Game();

    void start();
    bool isGameOver() const;
    Player* getCurrentPlayer() const { return currentPlayer; }
    void switchPlayer();

    Player* getPlayer1() const { return player1; }
    Player* getPlayer2() const { return player2; }
};

#endif // GAME_H
